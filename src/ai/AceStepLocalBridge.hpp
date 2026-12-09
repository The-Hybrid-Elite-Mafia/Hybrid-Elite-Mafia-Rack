#pragma once

#include "ai/AceStepTags.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace hem::ai {

// ACE-Step release_task request. BPM default 180s duration per CLAUDE.md.
struct ReleaseTaskRequest {
    TagSet                         tags;
    LyricScript                    lyrics;
    double                         bpm                 = 120.0;
    int                            durationSeconds     = 180;    // 3:00
    float                          audioCoverStrength  = 0.60f;
    int                            inferenceSteps      = 35;
    float                          guidanceScale       = 4.5f;
    // Optional source audio (WAV bytes). Empty means text-only task.
    std::vector<std::uint8_t>      srcAudioWavBytes;
    std::string                    srcAudioFilename    = "source.wav";
};

struct ReleaseTaskResponse {
    bool         ok = false;
    std::string  taskId;        // server-assigned; blank on failure
    std::string  rawBody;       // last raw HTTP response body
    int          httpStatus = 0;
};

struct QueryResultResponse {
    bool         ok = false;
    bool         completed = false;
    float        progress01 = 0.0f;
    std::string  stemAudioServerPath;   // path returned by server for /v1/audio?path=
    std::string  rawBody;
    int          httpStatus = 0;
};

// Multipart/form-data builder. Public for testing.
struct MultipartPart {
    std::string               name;
    std::string               filename;      // empty = plain text field
    std::string               contentType;   // if blank, text/plain
    std::vector<std::uint8_t> data;
};

std::string makeMultipartBoundary();
std::vector<std::uint8_t> buildMultipartBody(const std::vector<MultipartPart>& parts,
                                             const std::string& boundary);
std::string buildMultipartContentTypeHeader(const std::string& boundary);

// JSON-ish extraction helpers (no external deps).
std::string extractJsonString(const std::string& body, const std::string& key);
float       extractJsonNumber(const std::string& body, const std::string& key, float dflt = 0.0f);

// The bridge client. Only talks to 127.0.0.1 (configurable port). Uses
// WinHTTP on Windows, standard POSIX sockets on Linux. Returns a fully
// mocked response in unit tests via overrideTransportForTest().
class AceStepLocalBridge {
public:
    AceStepLocalBridge() = default;

    void setServer(const std::string& host, int port) {
        host_ = host.empty() ? std::string("127.0.0.1") : host;
        port_ = (port > 0 && port <= 65535) ? port : 8001;
    }
    const std::string& host() const noexcept { return host_; }
    int                port() const noexcept { return port_; }

    ReleaseTaskResponse  postReleaseTask(const ReleaseTaskRequest& req);
    QueryResultResponse  pollQueryResult(const std::string& taskId);

    // Download audio bytes via GET /v1/audio?path=<serverPath>.
    std::vector<std::uint8_t> downloadAudio(const std::string& serverPath);

    // --- Test hook. If set, every HTTP call returns these bytes instead of
    //     touching the network. Safe for the Linux sandbox and any unit test.
    using Responder = std::vector<std::uint8_t>(*)(const std::string& method,
                                                   const std::string& path,
                                                   const std::vector<std::uint8_t>& body,
                                                   const std::string& contentType,
                                                   int& httpStatusOut);
    void overrideTransportForTest(Responder r) noexcept { testResponder_ = r; }

private:
    std::vector<std::uint8_t> perform(const std::string& method,
                                      const std::string& path,
                                      const std::vector<std::uint8_t>& body,
                                      const std::string& contentType,
                                      int& httpStatusOut);

    std::string host_         = "127.0.0.1";
    int         port_         = 8001;
    Responder   testResponder_ = nullptr;
};

} // namespace hem::ai
