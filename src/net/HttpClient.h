// Blocking HTTP/1.1 client used by the runner's http_get/http_request builtins (the
// RetroAchievements patch in the game talks to retroachievements.org over HTTPS).
//
// One request runs on the calling thread; the runtime calls it from worker threads and
// delivers the answer to the game through the Async HTTP event (see MiscLib.cpp).
#ifndef GMR_NET_HTTPCLIENT_H
#define GMR_NET_HTTPCLIENT_H

#include <functional>
#include <string>
#include <vector>

namespace net {

struct Header {
    std::string name;
    std::string value;
};

struct Response {
    bool ok = false;        // a response arrived (any HTTP status)
    int httpStatus = 0;     // 200/401/... ; 0 when the transport failed
    std::string body;       // response body (dechunked)
    std::string error;      // transport failure description; empty when ok
};

// Called as the response body arrives: bytes so far, and the total from Content-Length
// (0 when the server did not say). Lets a caller show download progress.
using ProgressFn = std::function<void(long long got, long long total)>;

// Performs one request, following up to 5 redirects. `timeoutSeconds` limits each
// connection attempt, the TLS handshake and each read/write wait.
Response request(const std::string& method, const std::string& url,
                 const std::vector<Header>& headers, const std::string& body,
                 int timeoutSeconds = 20, const ProgressFn& onProgress = nullptr);

}  // namespace net

#endif
