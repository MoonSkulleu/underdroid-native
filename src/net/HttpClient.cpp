// Blocking HTTP/1.1 + TLS client (mbedTLS). See HttpClient.h for the contract.
#include "net/HttpClient.h"

#include <chrono>
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <fcntl.h>
#include <netdb.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#ifdef GMR_RA_TLS
#include "net_ca_bundle.h"
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/error.h>
#include <mbedtls/net_sockets.h>
#include <mbedtls/ssl.h>
#include <mbedtls/x509_crt.h>
#endif

namespace net {
namespace {

using Clock = std::chrono::steady_clock;

// --- URL ---------------------------------------------------------------------------------

struct Url {
    bool tls = false;
    std::string host;
    std::string port;
    std::string target;  // path + query, always starts with '/'
};

bool parseUrl(const std::string& url, Url& out) {
    size_t schemeEnd = url.find("://");
    if (schemeEnd == std::string::npos || schemeEnd == 0) return false;
    std::string scheme = url.substr(0, schemeEnd);
    for (char& c : scheme) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (scheme != "http" && scheme != "https") return false;
    out.tls = scheme == "https";

    size_t hostStart = schemeEnd + 3;
    if (hostStart >= url.size()) return false;
    size_t pathStart = url.find('/', hostStart);
    std::string authority = pathStart == std::string::npos
                                ? url.substr(hostStart)
                                : url.substr(hostStart, pathStart - hostStart);
    out.target = pathStart == std::string::npos ? "/" : url.substr(pathStart);
    if (authority.empty()) return false;

    if (authority[0] == '[') {  // IPv6 literal
        size_t close = authority.find(']');
        if (close == std::string::npos) return false;
        out.host = authority.substr(1, close - 1);
        if (close + 1 < authority.size() && authority[close + 1] == ':')
            out.port = authority.substr(close + 2);
    } else {
        size_t colon = authority.rfind(':');
        if (colon != std::string::npos && authority.find(':') == colon) {
            out.host = authority.substr(0, colon);
            out.port = authority.substr(colon + 1);
        } else {
            out.host = authority;
        }
    }
    if (out.port.empty()) out.port = out.tls ? "443" : "80";
    return !out.host.empty();
}

// Location header -> absolute URL (full and root-relative forms; the RA servers answer
// with full URLs).
std::string resolveLocation(const std::string& base, const std::string& loc) {
    if (loc.find("://") != std::string::npos) return loc;
    Url u;
    if (!parseUrl(base, u)) return loc;
    std::string prefix = (u.tls ? "https://" : "http://") + u.host;
    if ((u.tls && u.port != "443") || (!u.tls && u.port != "80")) prefix += ":" + u.port;
    if (!loc.empty() && loc[0] == '/') return prefix + loc;
    size_t slash = u.target.rfind('/');  // relative path
    return prefix + (slash == std::string::npos ? "/" : u.target.substr(0, slash + 1)) + loc;
}

std::string lowerCopy(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

// --- transport ---------------------------------------------------------------------------

#ifdef GMR_RA_TLS
std::string tlsError(int rc) {
    char buf[256];
    mbedtls_strerror(rc, buf, sizeof(buf));
    return buf;
}
#endif

// One TCP connection, optionally wrapped in TLS. Blocking sockets with SO_*TIMEO; every
// wait also has an overall deadline enforced by the caller loop.
struct Conn {
    int fd = -1;
    Clock::time_point deadline;
#ifdef GMR_RA_TLS
    mbedtls_ssl_context ssl;
    mbedtls_ssl_config conf;
    mbedtls_x509_crt ca;
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context ctr_drbg;
    bool tlsActive = false;
#endif

    Conn() {
#ifdef GMR_RA_TLS
        mbedtls_ssl_init(&ssl);
        mbedtls_ssl_config_init(&conf);
        mbedtls_x509_crt_init(&ca);
        mbedtls_entropy_init(&entropy);
        mbedtls_ctr_drbg_init(&ctr_drbg);
#endif
    }
    ~Conn() {
#ifdef GMR_RA_TLS
        if (tlsActive) mbedtls_ssl_close_notify(&ssl);
        mbedtls_ssl_free(&ssl);
        mbedtls_ssl_config_free(&conf);
        mbedtls_x509_crt_free(&ca);
        mbedtls_ctr_drbg_free(&ctr_drbg);
        mbedtls_entropy_free(&entropy);
#endif
        if (fd >= 0) close(fd);
    }
    Conn(const Conn&) = delete;
    Conn& operator=(const Conn&) = delete;

    bool connectTo(const Url& u, int timeoutSeconds, std::string& err) {
        addrinfo hints{};
        hints.ai_socktype = SOCK_STREAM;
        hints.ai_family = AF_UNSPEC;
        addrinfo* res = nullptr;
        int rc = getaddrinfo(u.host.c_str(), u.port.c_str(), &hints, &res);
        if (rc != 0) {
            err = "cannot resolve " + u.host + ": " + gai_strerror(rc);
            return false;
        }
        deadline = Clock::now() + std::chrono::seconds(timeoutSeconds);
        for (addrinfo* ai = res; ai; ai = ai->ai_next) {
            int s = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
            if (s < 0) continue;
            int flags = fcntl(s, F_GETFL, 0);
            fcntl(s, F_SETFL, flags | O_NONBLOCK);
            rc = ::connect(s, ai->ai_addr, ai->ai_addrlen);
            if (rc != 0 && errno == EINPROGRESS) {
                struct pollfd p{s, POLLOUT, 0};
                int waitMs = static_cast<int>(
                    std::chrono::duration_cast<std::chrono::milliseconds>(deadline - Clock::now()).count());
                if (waitMs < 0) waitMs = 0;
                rc = poll(&p, 1, waitMs);
                if (rc > 0) {
                    int soErr = 0;
                    socklen_t len = sizeof(soErr);
                    getsockopt(s, SOL_SOCKET, SO_ERROR, &soErr, &len);
                    rc = soErr == 0 ? 0 : -1;
                    if (rc != 0) errno = soErr;
                }
            }
            if (rc == 0) {
                fcntl(s, F_SETFL, flags);  // blocking again
                struct timeval tv{timeoutSeconds, 0};
                setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
                setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
                fd = s;
                freeaddrinfo(res);
                return true;
            }
            close(s);
        }
        freeaddrinfo(res);
        err = "cannot connect to " + u.host + ":" + u.port + " (" + strerror(errno) + ")";
        return false;
    }

    bool startTls(const std::string& host, std::string& err) {
#ifdef GMR_RA_TLS
        const char* pers = "gmrunner-ra";
        int rc = mbedtls_ctr_drbg_seed(&ctr_drbg, mbedtls_entropy_func, &entropy,
                                       reinterpret_cast<const unsigned char*>(pers), strlen(pers));
        if (rc != 0) {
            err = "rng: " + tlsError(rc);
            return false;
        }
        rc = mbedtls_x509_crt_parse(&ca, reinterpret_cast<const unsigned char*>(kCaBundlePEM),
                                    kCaBundlePEMLen + 1);
        if (rc != 0) {
            err = "ca bundle: " + tlsError(rc);
            return false;
        }
        rc = mbedtls_ssl_config_defaults(&conf, MBEDTLS_SSL_IS_CLIENT, MBEDTLS_SSL_TRANSPORT_STREAM,
                                         MBEDTLS_SSL_PRESET_DEFAULT);
        if (rc != 0) {
            err = "ssl config: " + tlsError(rc);
            return false;
        }
        mbedtls_ssl_conf_rng(&conf, mbedtls_ctr_drbg_random, &ctr_drbg);
        mbedtls_ssl_conf_ca_chain(&conf, &ca, nullptr);
        mbedtls_ssl_conf_authmode(&conf, MBEDTLS_SSL_VERIFY_REQUIRED);
        rc = mbedtls_ssl_setup(&ssl, &conf);
        if (rc != 0) {
            err = "ssl setup: " + tlsError(rc);
            return false;
        }
        mbedtls_ssl_set_hostname(&ssl, host.c_str());
        mbedtls_ssl_set_bio(&ssl, this, connSend, connRecv, nullptr);
        while ((rc = mbedtls_ssl_handshake(&ssl)) != 0) {
            if (rc != MBEDTLS_ERR_SSL_WANT_READ && rc != MBEDTLS_ERR_SSL_WANT_WRITE) {
                err = "tls handshake with " + host + ": " + tlsError(rc);
                return false;
            }
            if (Clock::now() > deadline) {
                err = "tls handshake with " + host + " timed out";
                return false;
            }
        }
        tlsActive = true;
        return true;
#else
        (void)host;
        err = "TLS is not built into this runner";
        return false;
#endif
    }

    // Writes everything or fails.
    bool writeAll(const char* data, size_t len, std::string& err) {
        size_t sent = 0;
        while (sent < len) {
            if (Clock::now() > deadline) {
                err = "write timed out";
                return false;
            }
#ifdef GMR_RA_TLS
            if (tlsActive) {
                int rc = mbedtls_ssl_write(&ssl,
                                           reinterpret_cast<const unsigned char*>(data + sent), len - sent);
                if (rc == MBEDTLS_ERR_SSL_WANT_READ || rc == MBEDTLS_ERR_SSL_WANT_WRITE) continue;
                if (rc < 0) {
                    err = "tls write: " + tlsError(rc);
                    return false;
                }
                sent += static_cast<size_t>(rc);
                continue;
            }
#endif
            ssize_t n = send(fd, data + sent, len - sent, MSG_NOSIGNAL);
            if (n < 0) {
                if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) continue;
                err = std::string("send: ") + strerror(errno);
                return false;
            }
            sent += static_cast<size_t>(n);
        }
        return true;
    }

    // Reads up to cap bytes. `got` carries the byte count for ReadResult::data.
    enum class ReadResult { data, closed, retry, error };
    ReadResult readSome(char* buf, size_t cap, long& got, std::string& err) {
        got = 0;
        if (Clock::now() > deadline) {
            err = "read timed out";
            return ReadResult::error;
        }
#ifdef GMR_RA_TLS
        if (tlsActive) {
            int rc = mbedtls_ssl_read(&ssl, reinterpret_cast<unsigned char*>(buf), cap);
            if (rc > 0) {
                got = rc;
                return ReadResult::data;
            }
            if (rc == 0 || rc == MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY) return ReadResult::closed;
            if (rc == MBEDTLS_ERR_SSL_WANT_READ || rc == MBEDTLS_ERR_SSL_WANT_WRITE)
                return ReadResult::retry;
            err = "tls read: " + tlsError(rc);
            return ReadResult::error;
        }
#endif
        ssize_t n = recv(fd, buf, cap, 0);
        if (n > 0) {
            got = n;
            return ReadResult::data;
        }
        if (n == 0) return ReadResult::closed;
        if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) {
            if (Clock::now() > deadline) {
                err = "read timed out";
                return ReadResult::error;
            }
            return ReadResult::retry;
        }
        err = std::string("recv: ") + strerror(errno);
        return ReadResult::error;
    }

#ifdef GMR_RA_TLS
    static int connSend(void* ctx, const unsigned char* buf, size_t len) {
        Conn* c = static_cast<Conn*>(ctx);
        ssize_t n = send(c->fd, buf, len, MSG_NOSIGNAL);
        if (n < 0) {
            if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK)
                return MBEDTLS_ERR_SSL_WANT_WRITE;
            return MBEDTLS_ERR_NET_SEND_FAILED;
        }
        return static_cast<int>(n);
    }
    static int connRecv(void* ctx, unsigned char* buf, size_t len) {
        Conn* c = static_cast<Conn*>(ctx);
        ssize_t n = recv(c->fd, buf, len, 0);
        if (n > 0) return static_cast<int>(n);
        if (n == 0) return MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY;
        if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) return MBEDTLS_ERR_SSL_WANT_READ;
        return MBEDTLS_ERR_NET_RECV_FAILED;
    }
#endif
};

// --- response parsing --------------------------------------------------------------------

struct HttpReply {
    int status = 0;
    std::string body;
    std::string location;  // set on redirects
    bool chunked = false;
    long contentLength = -1;
};

bool parseHead(const std::string& head, HttpReply& out, std::string& err) {
    size_t lineEnd = head.find("\r\n");
    std::string statusLine = head.substr(0, lineEnd == std::string::npos ? head.size() : lineEnd);
    if (statusLine.compare(0, 5, "HTTP/") != 0) {
        err = "malformed response";
        return false;
    }
    size_t sp1 = statusLine.find(' ');
    if (sp1 == std::string::npos) {
        err = "malformed status line";
        return false;
    }
    size_t sp2 = statusLine.find(' ', sp1 + 1);
    std::string code = statusLine.substr(sp1 + 1, sp2 == std::string::npos ? std::string::npos
                                                                          : sp2 - sp1 - 1);
    out.status = atoi(code.c_str());
    if (out.status <= 0) {
        err = "malformed status code";
        return false;
    }

    size_t pos = lineEnd == std::string::npos ? std::string::npos : lineEnd + 2;
    while (pos != std::string::npos && pos < head.size()) {
        size_t eol = head.find("\r\n", pos);
        std::string line = head.substr(pos, (eol == std::string::npos ? head.size() : eol) - pos);
        if (line.empty()) break;
        size_t colon = line.find(':');
        if (colon != std::string::npos) {
            std::string name = lowerCopy(line.substr(0, colon));
            size_t vStart = line.find_first_not_of(" \t", colon + 1);
            std::string value = vStart == std::string::npos ? "" : line.substr(vStart);
            if (name == "content-length") out.contentLength = atol(value.c_str());
            else if (name == "transfer-encoding" && lowerCopy(value).find("chunked") != std::string::npos)
                out.chunked = true;
            else if (name == "location") out.location = value;
        }
        pos = eol == std::string::npos ? std::string::npos : eol + 2;
    }
    return true;
}

std::string dechunk(const std::string& in) {
    std::string out;
    size_t pos = 0;
    while (pos < in.size()) {
        size_t eol = in.find("\r\n", pos);
        if (eol == std::string::npos) break;
        std::string sizeText = in.substr(pos, eol - pos);
        size_t semi = sizeText.find(';');  // chunk extensions
        if (semi != std::string::npos) sizeText = sizeText.substr(0, semi);
        char* end = nullptr;
        unsigned long size = strtoul(sizeText.c_str(), &end, 16);
        if (end == sizeText.c_str() || size == 0) break;
        if (eol + 2 + size > in.size()) break;
        out.append(in, eol + 2, size);
        pos = eol + 2 + size + 2;
    }
    return out;
}

bool bodyComplete(const std::string& raw, const HttpReply& head) {
    if (head.chunked) return raw.find("\r\n0\r\n\r\n") != std::string::npos ||
                          raw.compare(0, 5, "0\r\n\r\n") == 0;
    if (head.contentLength >= 0) return static_cast<long>(raw.size()) >= head.contentLength;
    return false;  // no length info: only the server closing ends it
}

// Reads one full response (headers + body) over `c`. `onProgress`, when given, is called
// with the body bytes read so far and the Content-Length total (0 when unknown).
bool readReply(Conn& c, HttpReply& out, std::string& err, const ProgressFn& onProgress = nullptr) {
    std::string buf;
    char tmp[8192];
    bool haveHead = false;
    size_t headerEnd = 0;
    std::string rawBody;
    bool closed = false;

    while (true) {
        if (haveHead && (closed || bodyComplete(rawBody, out))) break;

        long got = 0;
        switch (c.readSome(tmp, sizeof(tmp), got, err)) {
            case Conn::ReadResult::data:
                buf.append(tmp, static_cast<size_t>(got));
                break;
            case Conn::ReadResult::closed:
                if (!haveHead) {
                    if (err.empty()) err = "connection closed before the response";
                    return false;
                }
                closed = true;
                continue;
            case Conn::ReadResult::retry: continue;
            case Conn::ReadResult::error: return false;
        }

        if (!haveHead) {
            size_t he = buf.find("\r\n\r\n");
            if (he == std::string::npos) continue;
            headerEnd = he + 4;
            if (!parseHead(buf.substr(0, he + 2), out, err)) return false;
            haveHead = true;
        }
        rawBody = buf.substr(headerEnd);
        if (onProgress && haveHead)
            onProgress(static_cast<long long>(rawBody.size()),
                       out.contentLength > 0 ? static_cast<long long>(out.contentLength) : 0);
    }

    if (!haveHead) {
        if (err.empty()) err = "empty response";
        return false;
    }
    out.body = out.chunked ? dechunk(rawBody) : rawBody;
    if (out.contentLength >= 0 && static_cast<long>(out.body.size()) > out.contentLength)
        out.body.resize(static_cast<size_t>(out.contentLength));
    return true;
}

// --- request -----------------------------------------------------------------------------

std::string buildRequest(const std::string& method, const Url& u,
                         const std::vector<Header>& headers, const std::string& body) {
    std::string req = method + " " + u.target + " HTTP/1.1\r\n";
    req += "Host: " + u.host;
    if ((u.tls && u.port != "443") || (!u.tls && u.port != "80")) req += ":" + u.port;
    req += "\r\n";
    req += "Connection: close\r\n";
    bool haveUserAgent = false;
    for (const Header& h : headers) {
        if (lowerCopy(h.name) == "user-agent") haveUserAgent = true;
        req += h.name + ": " + h.value + "\r\n";
    }
    if (!haveUserAgent) req += "User-Agent: Mozilla/5.0 (Linux; gmrunner)\r\n";
    if (!body.empty() || method == "POST" || method == "PUT")
        req += "Content-Length: " + std::to_string(body.size()) + "\r\n";
    req += "\r\n";
    req += body;
    return req;
}

}  // namespace

Response request(const std::string& method, const std::string& url,
                 const std::vector<Header>& headers, const std::string& body, int timeoutSeconds,
                 const ProgressFn& onProgress) {
    Response resp;
    std::string currentUrl = url;
    std::string currentMethod = method;
    std::string currentBody = body;
    bool dropBody = false;  // after 301/302/303 the follow-up is a GET without a body

    for (int redirect = 0; redirect <= 5; ++redirect) {
        Url u;
        if (!parseUrl(currentUrl, u)) {
            resp.error = "bad url: " + currentUrl;
            return resp;
        }

        Conn conn;
        std::string err;
        if (!conn.connectTo(u, timeoutSeconds, err)) {
            resp.error = err;
            return resp;
        }
        if (u.tls && !conn.startTls(u.host, err)) {
            resp.error = err;
            return resp;
        }

        std::string req =
            buildRequest(currentMethod, u, headers, dropBody ? std::string() : currentBody);
        if (!conn.writeAll(req.data(), req.size(), err)) {
            resp.error = err;
            return resp;
        }

        HttpReply reply;
        if (!readReply(conn, reply, err, onProgress)) {
            resp.error = err;
            return resp;
        }

        bool redirecting = reply.status == 301 || reply.status == 302 || reply.status == 303 ||
                           reply.status == 307 || reply.status == 308;
        if (redirecting && !reply.location.empty() && redirect < 5) {
            currentUrl = resolveLocation(currentUrl, reply.location);
            if (reply.status == 301 || reply.status == 302 || reply.status == 303) {
                currentMethod = "GET";
                dropBody = true;
            }
            continue;
        }

        resp.ok = true;
        resp.httpStatus = reply.status;
        resp.body = reply.body;
        return resp;
    }

    resp.error = "too many redirects";
    return resp;
}

}  // namespace net
