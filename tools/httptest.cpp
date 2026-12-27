// Standalone check for the HTTP/TLS client: performs real requests against
// retroachievements.org (no credentials, read-only endpoints) and prints the results.
// Build: it is added by the root CMakeLists when GMR_RA_TLS is on and not a phone build.
#include <cstdio>
#include <string>

#include "net/HttpClient.h"

static int failures = 0;

static void expect(bool cond, const char* what) {
    std::printf("[%s] %s\n", cond ? " ok " : "FAIL", what);
    if (!cond) ++failures;
}

int main() {
    // 1. HTTPS reachability: the RA site answers over TLS.
    {
        net::Response r = net::request("GET", "https://retroachievements.org/", {}, "");
        expect(r.ok, "https GET reaches the server");
        expect(r.httpStatus == 200 || r.httpStatus == 403,
               "https GET returns an HTTP status");
        std::printf("       status=%d bytes=%zu\n", r.httpStatus, r.body.size());
    }

    // 2. The game's login call with wrong credentials: the API answers HTTP 401 with a JSON
    //    body, which is what the game reads (transport ok + result). This is the exact shape
    //    the patched game depends on.
    {
        net::Response r = net::request(
            "GET",
            "https://retroachievements.org/dorequest.php?u=gmrunner_not_a_user&p=not_the_password"
            "&r=login2",
            {{"User-Agent", "Undertale/1.1.2"}}, "");
        expect(r.ok, "login2 request completes over TLS");
        expect(r.body.find("\"Success\":") != std::string::npos, "login2 answers JSON");
        expect(r.body.find("\"invalid_credentials\"") != std::string::npos ||
                   r.body.find("\"Success\":true") != std::string::npos,
               "login2 reports the credential result");
        std::printf("       status=%d answer: %.160s\n", r.httpStatus, r.body.c_str());
    }

    // 3. HTTP (plain) still works, in case a URL without TLS is ever used.
    {
        net::Response r = net::request("GET", "http://example.com/", {}, "");
        expect(r.ok && r.httpStatus == 200, "plain HTTP GET works");
    }

    // 4. A dead host fails cleanly with an error message.
    {
        net::Response r = net::request("GET", "https://nonexistent.invalid/", {}, "");
        expect(!r.ok && !r.error.empty(), "dead host reports an error");
        std::printf("       error: %s\n", r.error.c_str());
    }

    std::printf(failures ? "\n%d FAILURE(S)\n" : "\nall HTTP/TLS checks passed\n", failures);
    return failures ? 1 : 0;
}
