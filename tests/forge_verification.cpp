// Hybrid Elite Mafia -- RiffForge Studio
// forge_verification: automated DSP + DAW core verification.
// Every phase of the build must end with this program exiting 0 with
// "[PASS]" on every check and no "[FAIL]" lines in stdout.

#include "core/AudioBuffer.hpp"
#include "core/DbHelpers.hpp"
#include "core/RingBuffer.hpp"
#include "core/SimdDetect.hpp"
#include "daw/Transport.hpp"
#include "daw/Clip.hpp"

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <string>
#include <thread>
#include <vector>

namespace {

int g_passes = 0;
int g_fails  = 0;

void check(bool condition, const char* name, const std::string& detail = {}) {
    if (condition) {
        std::printf("[PASS] %s%s%s\n", name,
                    detail.empty() ? "" : "  -- ",
                    detail.c_str());
        ++g_passes;
    } else {
        std::printf("[FAIL] %s%s%s\n", name,
                    detail.empty() ? "" : "  -- ",
                    detail.c_str());
        ++g_fails;
    }
}

bool approxEqual(float a, float b, float eps) noexcept {
    return std::fabs(a - b) <= eps;
}

// ---- Individual gates -----------------------------------------------------

void gate_DbRoundtrip() {
    const float tests[] = {-60.0f, -30.0f, -12.0f, -6.0f, -3.0f, 0.0f, 3.0f, 6.0f};
    bool ok = true;
    for (float db : tests) {
        const float lin = hem::dbToLinear(db);
        const float rt  = hem::linearToDb(lin);
        if (!approxEqual(rt, db, 0.001f)) { ok = false; break; }
    }
    check(ok, "dB <-> linear roundtrip within 0.001 dB");

    check(hem::dbToLinear(0.0f) == 1.0f, "0 dB == unity linear gain");
    check(hem::dbToLinear(hem::kMinDb - 10.0f) == 0.0f, "below kMinDb clamps to 0.0");
}

void gate_SanitizeSample() {
    float v = std::nanf("");
    bool fixed = hem::sanitizeSample(v);
    check(fixed && v == 0.0f, "NaN sample sanitized to 0.0");

    v = std::numeric_limits<float>::infinity();
    fixed = hem::sanitizeSample(v);
    check(fixed && std::isfinite(v), "Infinity sample sanitized to finite");

    v = 0.5f;
    fixed = hem::sanitizeSample(v);
    check(!fixed && v == 0.5f, "Clean sample unchanged by sanitize");
}

void gate_AudioBufferBasics() {
    hem::AudioBuffer buf(2, 512);
    check(buf.numChannels() == 2 && buf.numFrames() == 512,
          "AudioBuffer dimensions after resize");

    for (int c = 0; c < 2; ++c)
        for (int i = 0; i < 512; ++i) buf.channel(c)[i] = 0.25f;

    check(approxEqual(buf.peakAbs(),  0.25f, 1e-7f), "peakAbs matches filled value");
    check(approxEqual(buf.rms(),      0.25f, 1e-6f), "rms of constant 0.25 == 0.25");

    buf.clear();
    check(buf.peakAbs() == 0.0f, "clear() zeros the whole buffer");
}

void gate_AudioBufferGainUnity() {
    // Mandatory quality gate: unity gain (0.0 dB delta) when nothing modifies
    // the signal. applyGain(1.0) and copyFrom(src, 1.0) must be bit-exact.
    hem::AudioBuffer src(1, 256);
    for (int i = 0; i < 256; ++i)
        src.channel(0)[i] = std::sin(static_cast<float>(i) * 0.1f);

    hem::AudioBuffer dst(1, 256);
    dst.copyFrom(src, 1.0f);
    bool exact = true;
    for (int i = 0; i < 256; ++i)
        if (src.channel(0)[i] != dst.channel(0)[i]) { exact = false; break; }
    check(exact, "copyFrom(src, 1.0) is bit-exact");

    dst.applyGain(1.0f);
    exact = true;
    for (int i = 0; i < 256; ++i)
        if (src.channel(0)[i] != dst.channel(0)[i]) { exact = false; break; }
    check(exact, "applyGain(1.0) is bit-exact (unity-gain bypass)");
}

void gate_NoClippingOnDefaultLoad() {
    // Mandatory quality gate: "no clipping (>0 dBFS) on default load".
    // A default load is a single clip at unity, summed through the mixer bus
    // -- so one clip at gain 1 feeding an empty bus must never exceed 0 dBFS.
    hem::AudioBuffer bus(2, 1024);
    hem::AudioBuffer clip(2, 1024);

    for (int c = 0; c < 2; ++c)
        for (int i = 0; i < 1024; ++i)
            clip.channel(c)[i] = 0.9f * std::sin(static_cast<float>(i) * 0.05f);

    bus.addFrom(clip, 1.0f);
    const float peak = bus.peakAbs();
    const float peakDb = hem::linearToDb(peak);
    check(peak <= 1.0f, "default-load peak <= 1.0 (0 dBFS)",
          "measured " + std::to_string(peakDb) + " dBFS");
}

void gate_GainRamp() {
    hem::AudioBuffer buf(1, 4);
    for (int i = 0; i < 4; ++i) buf.channel(0)[i] = 1.0f;
    buf.applyGainRamp(0.0f, 1.0f);
    // Linear ramp step = 0.25; samples become 0.0, 0.25, 0.50, 0.75
    const float expected[4] = {0.0f, 0.25f, 0.5f, 0.75f};
    bool ok = true;
    for (int i = 0; i < 4; ++i)
        if (!approxEqual(buf.channel(0)[i], expected[i], 1e-6f)) { ok = false; break; }
    check(ok, "applyGainRamp produces a linear fade");
}

void gate_RingBufferSpsc() {
    hem::FloatRingBuffer rb(1024);
    check(rb.capacity() >= 1024, "RingBuffer capacity rounded to power of two");

    constexpr std::size_t kTotal = 200000;
    std::vector<float> produced(kTotal);
    for (std::size_t i = 0; i < kTotal; ++i)
        produced[i] = static_cast<float>(i) * 0.001f;

    std::vector<float> consumed(kTotal, -999.0f);
    std::atomic<bool>  done{false};

    std::thread prod([&] {
        std::size_t off = 0;
        while (off < kTotal) {
            const std::size_t chunk = std::min<std::size_t>(97, kTotal - off);
            const std::size_t n = rb.push(produced.data() + off, chunk);
            off += n;
            if (n == 0) std::this_thread::yield();
        }
        done.store(true, std::memory_order_release);
    });

    std::thread cons([&] {
        std::size_t off = 0;
        while (off < kTotal) {
            const std::size_t chunk = std::min<std::size_t>(131, kTotal - off);
            const std::size_t n = rb.pop(consumed.data() + off, chunk);
            off += n;
            if (n == 0 && done.load(std::memory_order_acquire) && rb.empty()) break;
        }
    });

    prod.join();
    cons.join();

    bool ok = true;
    for (std::size_t i = 0; i < kTotal; ++i)
        if (consumed[i] != produced[i]) { ok = false; break; }
    check(ok, "SPSC RingBuffer preserves order over 200k samples");
}

void gate_TransportBeats() {
    hem::Transport t;
    t.setSampleRate(48000.0);
    t.setBpm(120.0);

    // At 120 BPM, one beat = 0.5s = 24000 samples.
    check(approxEqual(static_cast<float>(t.beatsToSamples(1.0)), 24000.0f, 1e-3f),
          "Transport: 1 beat at 120 BPM / 48 kHz == 24000 samples");

    t.setPositionSamples(96000); // 2 seconds == 4 beats
    check(approxEqual(static_cast<float>(t.positionBeats()), 4.0f, 1e-6f),
          "Transport: 96000 samples -> 4.0 beats");

    t.setState(hem::Transport::State::Playing);
    t.advance(24000);
    check(t.positionSamples() == 120000, "Transport: advance moves position when playing");

    t.setState(hem::Transport::State::Stopped);
    t.advance(24000);
    check(t.positionSamples() == 120000, "Transport: advance is no-op when stopped");
}

void gate_ClipNonDestructive() {
    hem::AudioClip clip("test-clip", 1, 48000);
    auto& p = clip.placement();
    p.timelineStartSamples = 1000;
    p.lengthSamples        = 24000;
    p.sourceOffsetSamples  = 500;
    p.fadeInSamples        = 480.0f;
    p.fadeOutSamples       = 480.0f;
    p.gainLinear           = 1.0f;

    check(!clip.contains(999),     "Clip does not contain sample before start");
    check(clip.contains(1000),     "Clip contains the start sample");
    check(clip.contains(24999),    "Clip contains the last sample before end");
    check(!clip.contains(25000),   "Clip does not contain the end-exclusive sample");

    // Slip offset
    check(clip.timelineToSource(1000) == 500, "Clip slip offset applied at start");
    check(clip.timelineToSource(2000) == 1500, "Clip slip offset applied mid-clip");

    // Fade-in at the very first sample is 0, mid-ramp at half-fade is 0.5.
    check(approxEqual(clip.gainAt(1000), 0.0f, 1e-6f),           "Fade-in starts at 0");
    check(approxEqual(clip.gainAt(1240), 0.5f, 1e-3f),           "Fade-in at half point is 0.5");
    check(approxEqual(clip.gainAt(10000), 1.0f, 1e-6f),          "Clip mid-body plays at unity");
    check(approxEqual(clip.gainAt(24999), 0.0f, 1e-2f),          "Fade-out reaches 0 at end");
}

void gate_SimdDetect() {
    const auto& f = hem::simdFeatures();
    // On any x86_64 host (Windows i7-14700HX or the CI Linux sandbox) SSE2
    // is mandatory per the SysV / MSVC x64 ABI. On non-x86 hosts, the
    // detector reports scalar -- which is still a valid pass.
#if defined(__x86_64__) || defined(_M_X64)
    check(f.sse2, "SIMD: SSE2 is present on x86_64", std::string(hem::simdDescription()));
#else
    (void)f;
    check(true, "SIMD: non-x86 host, scalar is acceptable", std::string(hem::simdDescription()));
#endif
}

} // namespace

int main() {
    std::printf("Hybrid Elite Mafia -- RiffForge Studio: forge_verification v0.1\n");
    std::printf("---------------------------------------------------------------\n");

    gate_DbRoundtrip();
    gate_SanitizeSample();
    gate_AudioBufferBasics();
    gate_AudioBufferGainUnity();
    gate_NoClippingOnDefaultLoad();
    gate_GainRamp();
    gate_RingBufferSpsc();
    gate_TransportBeats();
    gate_ClipNonDestructive();
    gate_SimdDetect();

    std::printf("---------------------------------------------------------------\n");
    std::printf("Results: %d passed, %d failed\n", g_passes, g_fails);
    return g_fails == 0 ? 0 : 1;
}
