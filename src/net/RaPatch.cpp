// Auto-patch for RetroAchievements: applies the official compatibility patch
// (github.com/RetroAchievements/RAPatches, Standalone/41157-Undertale) to the game's data.win
// on the device, so the player does not need a desktop patcher. The patched game then runs its
// own login/achievement flow over HTTPS (see MiscLib.cpp, http_request).
//
// Idempotent and conservative: an already-patched file is left alone, and a file that is not
// Undertale is never touched (it is recognized by MD5 or by the game name inside GEN8).
#include "net/RaPatch.h"

#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#include "net/HttpClient.h"
#include "util/Hash.h"

#include "miniz/miniz.h"
#include "xdelta3/xdelta3.h"

namespace ra {
namespace {

constexpr const char* kPatchZipUrl =
    "https://github.com/RetroAchievements/RAPatches/raw/refs/heads/main/"
    "Standalone/41157-Undertale.zip";
// md5 of the patched data.win (it matches RA_parameters.dll inside the official patch) and of
// the untouched Undertale 1.1.2 Steam data.win.
constexpr const char* kPatchedMd5 = "8be4156cf71966284601e897563e1f56";
constexpr const char* kSteamOrigMd5 = "5903fc5cb042a728d4ad8ee9e949c6eb";
// Base64 of kPatchedMd5, exactly what the official RA_parameters.dll contains.
constexpr const char* kParamsBase64 = "OGJlNDE1NmNmNzE5NjYyODQ2MDFlODk3NTYzZTFmNTY=";

// The last run's state, read by the menu while ensurePatched runs on its own thread.
std::atomic<int> g_state{PATCH_IDLE};
std::atomic<int> g_percent{0};
std::mutex g_mutex;
std::string g_detail;

void setStatus(PatchState state, int percent, std::string detail = "") {
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_detail = std::move(detail);
    }
    g_percent.store(percent);
    g_state.store(state);  // published last: the state is what the reader acts on
}

// Just the progress (the download calls this per read; it must stay cheap).
void setPercent(int percent) { g_percent.store(percent); }

void logLine(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "[ra] ");
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
}

bool slurp(const std::string& path, std::string& out) {
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return false;
    out.clear();
    char buf[1 << 16];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), f)) > 0) out.append(buf, n);
    fclose(f);
    return true;
}

bool spit(const std::string& path, const void* data, size_t size) {
    // Write beside the target and rename, so an interrupted run never leaves a half file.
    std::string tmp = path + ".underdroid-tmp";
    FILE* f = fopen(tmp.c_str(), "wb");
    if (!f) return false;
    bool ok = size == 0 || fwrite(data, 1, size, f) == size;
    ok = fclose(f) == 0 && ok;
    if (!ok) {
        remove(tmp.c_str());
        return false;
    }
    remove(path.c_str());  // rename over an existing file is not portable on Windows
    return rename(tmp.c_str(), path.c_str()) == 0;
}

std::string md5Of(const std::string& data) {
    return gm::md5Hex(reinterpret_cast<const uint8_t*>(data.data()), data.size());
}

// The game name lives inside the GEN8 header near the start of the file; anything else that is
// not the known Steam original is left alone.
bool looksLikeUndertale(const std::string& data) {
    // The game's name sits deep inside the data file (tens of megabytes in), so the whole
    // file is searched: a data.win whose md5 is not the known Steam one must still be found.
    return data.find("UNDERTALE") != std::string::npos;
}

// VCDIFF decode with the original file as the source.
bool applyDelta(const std::string& orig, const std::string& delta, std::string& out, std::string& err) {
    // The patched file is a little larger than the original; retry with double the room if the
    // first guess is short.
    for (int attempt = 0; attempt < 2; ++attempt) {
        out.resize(orig.size() + orig.size() / 8 + (32u << 20) * (1u << attempt));

        xd3_config config;
        xd3_stream stream;
        xd3_source source;
        memset(&config, 0, sizeof(config));
        memset(&stream, 0, sizeof(stream));
        memset(&source, 0, sizeof(source));
        xd3_init_config(&config, 0);
        int rc = xd3_config_stream(&stream, &config);
        if (rc == 0) {
            source.blksize = orig.size();
            source.max_winsize = orig.size();
            source.curblkno = 0;
            source.onblk = orig.size();
            source.curblk = reinterpret_cast<const uint8_t*>(orig.data());
            source.name = "data.win";
            rc = xd3_set_source(&stream, &source);
        }
        usize_t outSize = out.size();
        if (rc == 0)
            rc = xd3_decode_stream(&stream, reinterpret_cast<const uint8_t*>(delta.data()), delta.size(),
                                   reinterpret_cast<uint8_t*>(&out[0]), &outSize, out.size());
        xd3_free_stream(&stream);
        if (rc == 0) {
            out.resize(outSize);
            return true;
        }
        err = xd3_strerror(rc);
    }
    out.clear();
    return false;
}

// Pulls the .xdelta members (Steam and GOG variants) out of the downloaded patch archive.
bool extractDeltas(const std::string& zip, std::vector<std::string>& deltas) {
    mz_zip_archive archive;
    memset(&archive, 0, sizeof(archive));
    if (!mz_zip_reader_init_mem(&archive, zip.data(), zip.size(), 0)) {
        logLine("the downloaded patch is not a zip archive");
        return false;
    }
    for (mz_uint i = 0; i < mz_zip_reader_get_num_files(&archive); ++i) {
        mz_zip_archive_file_stat st;
        if (!mz_zip_reader_file_stat(&archive, i, &st) || st.m_is_directory) continue;
        if (strlen(st.m_filename) < 7 || strcmp(st.m_filename + strlen(st.m_filename) - 7, ".xdelta") != 0)
            continue;
        size_t size = 0;
        void* mem = mz_zip_reader_extract_to_heap(&archive, i, &size, 0);
        if (!mem) {
            logLine("cannot extract %s from the patch archive", st.m_filename);
            continue;
        }
        logLine("patch member: %s (%zu bytes)", st.m_filename, size);
        deltas.emplace_back(static_cast<char*>(mem), size);
        mz_free(mem);
    }
    mz_zip_reader_end(&archive);
    return !deltas.empty();
}

}  // namespace

PatchStatus status() {
    PatchStatus s;
    s.state = static_cast<PatchState>(g_state.load());
    s.percent = g_percent.load();
    std::lock_guard<std::mutex> lock(g_mutex);
    s.detail = g_detail;
    return s;
}

bool ensurePatched(const std::string& dataPath) {
    std::string data;
    if (!slurp(dataPath, data) || data.empty()) {
        logLine("cannot read %s", dataPath.c_str());
        return false;
    }
    const std::string md5 = md5Of(data);
    if (md5 == kPatchedMd5) {  // already patched
        setStatus(PATCH_DONE, 100);
        return false;
    }

    // Only ever touch the known Undertale data file.
    if (md5 != kSteamOrigMd5 && !looksLikeUndertale(data)) {
        logLine("data.win (md5 %s) is not a known Undertale file: leaving it alone", md5.c_str());
        setStatus(PATCH_ERROR, 0, "data.win not recognized");
        return false;
    }

    logLine("Undertale data file found (md5 %s): applying the RetroAchievements patch", md5.c_str());
    logLine("downloading the official patch from RetroAchievements/RAPatches ...");
    setStatus(PATCH_RUNNING, 10);
    long long loggedAt = 0;
    net::ProgressFn progress = [&](long long got, long long total) {
        if (total > 0) setPercent(10 + static_cast<int>(got * 45 / total));  // the download is 10..55
        if (got - loggedAt >= 8 << 20 || (total > 0 && got >= total)) {
            loggedAt = got;
            logLine("download %lld/%lld MB", got >> 20, total > 0 ? total >> 20 : 0);
        }
    };
    net::Response zip = net::request("GET", kPatchZipUrl, {}, "", 120, progress);
    if (!zip.ok || zip.body.empty()) {
        logLine("patch download failed: %s", zip.error.empty() ? "empty answer" : zip.error.c_str());
        setStatus(PATCH_ERROR, 0, zip.error.empty() ? "download failed" : zip.error);
        return false;
    }
    logLine("downloaded %zu bytes", zip.body.size());
    setStatus(PATCH_RUNNING, 55);

    std::vector<std::string> deltas;
    {
        char hex[3 * 33];
        for (int i = 0; i < 32 && i < (int)zip.body.size(); ++i)
            snprintf(hex + i * 3, 4, "%02x ", (unsigned char)zip.body[i]);
        logLine("download head (%zu bytes, http %d): %s", zip.body.size(), zip.httpStatus, hex);
    }
    if (!extractDeltas(zip.body, deltas)) {
        setStatus(PATCH_ERROR, 0, "bad patch file");
        return false;
    }
    setStatus(PATCH_RUNNING, 70);

    std::string patched, err;
    bool ok = false;
    for (const std::string& delta : deltas) {
        err.clear();
        if (applyDelta(data, delta, patched, err) && md5Of(patched) == kPatchedMd5) {
            ok = true;
            break;
        }
        logLine("this delta does not fit the data file%s%s", err.empty() ? "" : ": ", err.c_str());
    }
    if (!ok) {
        logLine("no official delta matches this data file (wrong game version?); leaving it as it is");
        setStatus(PATCH_ERROR, 0, "data.win version not supported");
        return false;
    }
    setStatus(PATCH_RUNNING, 90);

    if (!spit(dataPath, patched.data(), patched.size())) {
        logLine("cannot write the patched file");
        setStatus(PATCH_ERROR, 0, "cannot write data.win");
        return false;
    }
    // The game checks this file next to data.win (44 base64 bytes: the patched md5).
    std::string paramsDir = dataPath;
    size_t slash = paramsDir.rfind('/');
    paramsDir = slash == std::string::npos ? std::string(".") : paramsDir.substr(0, slash);
    spit(paramsDir + "/RA_parameters.dll", kParamsBase64, strlen(kParamsBase64));
    logLine("data.win patched (%zu bytes) + RA_parameters.dll written: RetroAchievements is ready",
            patched.size());
    setStatus(PATCH_DONE, 100);
    return true;
}

}  // namespace ra
