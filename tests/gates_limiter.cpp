// Master limiter gates (D8): the master bus used to end in a hard clip
// (std::clamp to +/-1). It now ends in a true-peak look-ahead limiter.
// These gates measure what the limiter does to real signals: ceiling held
// on the sample peaks and between samples, distortion far below a clip,
// bit-exact pass-through under the ceiling, release, real-time safety,
// and the engine-level wiring (live output and bounces).

#include "AllocProbe.hpp"
#include "TestKit.hpp"

#include "audio/AudioIo.hpp"
#include "daw/Timeline.hpp"
#include "dsp/Limiter.hpp"
#include "midi/PatternForge.hpp"
#include "project/BounceEngine.hpp"
#include "ui/ControlManifest.hpp"
#include "ui/EngineGlue.hpp"
#include "ui/ParamBus.hpp"

#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace hem::test {

namespace {

constexpr double kSr = 48000.0;
constexpr double kPi = 3.14159265358979323846;

std::string fmt(double v) {
    char b[48];
    std::snprintf(b, sizeof b, "%.6g", v);
    return b;
}

double toDb(double v) { return 20.0 * std::log10(std::max(v, 1e-12)); }

std::vector<float> sine(double freq, double amp, std::size_t n, double phase = 0.0) {
    std::vector<float> v(n);
    for (std::size_t i = 0; i < n; ++i)
        v[i] = static_cast<float>(amp * std::sin(2.0 * kPi * freq * static_cast<double>(i) / kSr + phase));
    return v;
}

float samplePeak(const std::vector<float>& v, std::size_t from = 0) {
    float p = 0.0f;
    for (std::size_t i = from; i < v.size(); ++i) p = std::max(p, std::fabs(v[i]));
    return p;
}

// Independent true-peak meter for a stretch inside a longer buffer: 16x
// windowed-sinc interpolation that reads the real neighbours on both sides
// (a meter that sees only the stretch treats its cut ends as a jump and
// reads the ringing of that jump as a peak).
float truePeakBetween(const std::vector<float>& x, std::size_t from, std::size_t to) {
    constexpr int kOs = 16, kHalf = 32;
    float peak = 0.0f;
    for (std::size_t i = from; i < to; ++i) {
        peak = std::max(peak, std::fabs(x[i]));
        for (int p = 1; p < kOs; ++p) {
            const double t = static_cast<double>(i) + static_cast<double>(p) / kOs;
            double acc = 0.0;
            for (int k = -kHalf + 1; k <= kHalf; ++k) {
                const auto j = static_cast<std::int64_t>(i) + k;
                if (j < 0 || j >= static_cast<std::int64_t>(x.size())) continue;
                const double d = t - static_cast<double>(j);
                acc += static_cast<double>(x[static_cast<std::size_t>(j)]) *
                       std::sin(kPi * d) / (kPi * d) *
                       0.5 * (1.0 + std::cos(kPi * d / (kHalf + 0.5)));
            }
            peak = std::max(peak, static_cast<float>(std::fabs(acc)));
        }
    }
    return peak;
}

// Harmonic distortion + noise of a steady sine of frequency f, measured on
// `n` samples from `from` (a whole number of cycles): power left after
// removing the fundamental (DFT bin at f), relative to the fundamental.
double thdN(const std::vector<float>& v, std::size_t from, std::size_t n, double f) {
    std::complex<double> acc{0.0, 0.0};
    double total = 0.0, mean = 0.0;
    for (std::size_t i = 0; i < n; ++i) mean += static_cast<double>(v[from + i]);
    mean /= static_cast<double>(n);
    for (std::size_t i = 0; i < n; ++i) {
        const double x = static_cast<double>(v[from + i]) - mean;
        total += x * x;
        const double w = 2.0 * kPi * f * static_cast<double>(i) / kSr;
        acc += std::complex<double>(x * std::cos(w), -x * std::sin(w));
    }
    const double fund = 2.0 * std::norm(acc) / static_cast<double>(n);   // power of the fundamental * n
    const double rest = std::max(total - fund, 1e-30);
    return 10.0 * std::log10(rest / std::max(fund, 1e-30));
}

// ---------------------------------------------------------------------------

void gate_Limiter_HoldsTheCeiling() {
    hem::dsp::TruePeakLimiter lim;
    lim.prepare(kSr);   // -1 dBTP
    const float ceil = lim.ceilingLinear();

    // 1 kHz at +6 dBFS: the old master clamp squared this off.
    auto l = sine(1000.0, 2.0, 48000);
    auto r = l;
    lim.process(l.data(), r.data(), l.size());
    const float sp  = std::max(samplePeak(l), samplePeak(r));
    const float tp  = truePeakBetween(l, 64, l.size() - 64);
    check(std::fabs(ceil - 0.891251f) < 1e-4f && sp <= ceil && sp > ceil * 0.97f,
          "Limiter: +6 dBFS 1 kHz sine comes out with its sample peak at the -1 dB ceiling",
          "ceiling=" + fmt(toDb(ceil)) + " dB, peak=" + fmt(toDb(sp)) + " dB");
    check(toDb(tp) <= -1.0 + 0.1,
          "Limiter: true peak (16x oversampled) of the limited sine stays at or under -1 dBTP (+0.1 dB tolerance)",
          "true peak=" + fmt(toDb(tp)) + " dBTP");

    std::size_t clipped = 0;
    for (std::size_t i = 0; i < l.size(); ++i)
        if (std::fabs(l[i]) >= 0.99999f || std::fabs(r[i]) >= 0.99999f) ++clipped;
    check(clipped == 0, "Limiter: no sample reaches full scale", "clipped=" + std::to_string(clipped));

    // Inter-sample peak: a sine at fs/4 sampled 45 degrees off its peaks.
    // Every sample is 0.85, but the waveform between them peaks at 1.2.
    std::vector<float> isl(9600), isr(9600);
    for (std::size_t i = 0; i < isl.size(); ++i)
        isl[i] = isr[i] = static_cast<float>(1.2 * std::sin(kPi / 2.0 * static_cast<double>(i) + kPi / 4.0));
    const float inTp = truePeakBetween(isl, 64, isl.size() - 64);
    const float inSp = samplePeak(isl);
    hem::dsp::TruePeakLimiter lim2;
    lim2.prepare(kSr);
    lim2.process(isl.data(), isr.data(), isl.size());
    const float outTp = truePeakBetween(isl, 2400, isl.size() - 64);
    check(inSp < 0.8486f && toDb(inTp) > 1.5 && toDb(outTp) <= -1.0 + 0.1,
          "Limiter: catches a peak that falls between samples (sample peak under the ceiling, true peak over it)",
          "in: true peak=" + fmt(toDb(inTp)) + " dBTP; out: true peak=" + fmt(toDb(outTp)) + " dBTP");
}

void gate_Limiter_CleanerThanAClip() {
    const auto src = sine(1000.0, 2.0, 48000);
    // What the old master did.
    std::vector<float> clip = src;
    for (auto& s : clip) s = std::clamp(s, -1.0f, 1.0f);

    hem::dsp::TruePeakLimiter lim;
    lim.prepare(kSr);
    auto l = src, r = src;
    lim.process(l.data(), r.data(), l.size());

    // 0.5 s from 0.25 s in: 500 whole cycles of 1 kHz.
    const double clipThd = thdN(clip, 12000, 24000, 1000.0);
    const double limThd  = thdN(l,    12000, 24000, 1000.0);
    check(limThd < -40.0 && limThd < clipThd - 20.0,
          "Limiter: THD+N of the limited +6 dBFS sine is under -40 dB, 20+ dB cleaner than the old hard clip",
          "limiter=" + fmt(limThd) + " dB, hard clip=" + fmt(clipThd) + " dB");
}

void gate_Limiter_TransparentBelowCeiling() {
    hem::dsp::TruePeakLimiter lim;
    lim.prepare(kSr);
    const auto L = static_cast<std::size_t>(lim.latency());
    const auto srcL = sine(440.0, 0.5, 9600);
    const auto srcR = sine(660.0, 0.3, 9600, 1.0);
    auto l = srcL, r = srcR;
    lim.process(l.data(), r.data(), l.size());
    bool exact = true;
    for (std::size_t i = 0; i < L && exact; ++i) exact = (l[i] == 0.0f && r[i] == 0.0f);
    for (std::size_t i = L; i < l.size() && exact; ++i)
        exact = (l[i] == srcL[i - L] && r[i] == srcR[i - L]);
    check(exact && L > 0 && L < static_cast<std::size_t>(0.005 * kSr),
          "Limiter: material under the ceiling passes bit-exact, delayed by the look-ahead (under 5 ms)",
          "latency=" + std::to_string(L) + " frames (" + fmt(1000.0 * static_cast<double>(L) / kSr) + " ms)");
}

void gate_Limiter_LooksAheadAndReleases() {
    hem::dsp::TruePeakLimiter lim;
    lim.prepare(kSr);
    const auto L = static_cast<std::size_t>(lim.latency());
    // Quiet 220 Hz bed, one 2 ms burst at 4x the ceiling, then quiet again.
    auto l = sine(220.0, 0.25, 48000 + 24000);
    for (std::size_t i = 4800; i < 4896; ++i) l[i] = 3.6f * ((i / 4) % 2 ? 1.0f : -1.0f);
    const auto src = l;
    auto r = l;
    std::vector<float> gain(l.size());
    for (std::size_t i = 0; i < l.size(); ++i) {
        lim.processFrame(l[i], r[i]);
        gain[i] = lim.currentGain();
    }
    // The burst arrives at the output at 4800 + L; the gain must already be
    // down by then (it started moving inside the look-ahead window).
    const float atBurst = gain[4800 + L - 6];
    float burstPeak = 0.0f;
    for (std::size_t i = 4800 + L; i < 4896 + L; ++i) burstPeak = std::max(burstPeak, std::fabs(l[i]));
    check(atBurst < 0.3f && burstPeak <= lim.ceilingLinear(),
          "Limiter: gain is already down when a sudden peak arrives (look-ahead, no overshoot)",
          "gain at arrival=" + fmt(atBurst) + " burst out=" + fmt(toDb(burstPeak)) + " dB");

    // 50 ms release: 30 ms after the burst the gain is partly back; half a
    // second after, fully transparent again.
    const float g30  = gain[4896 + L + static_cast<std::size_t>(0.030 * kSr)];
    const std::size_t later = 4896 + L + static_cast<std::size_t>(0.500 * kSr);
    bool backToExact = true;
    for (std::size_t i = later; i < l.size() && backToExact; ++i) backToExact = (l[i] == src[i - L]);
    check(g30 > 0.3f && g30 < 0.95f && gain[later] == 1.0f && backToExact,
          "Limiter: releases smoothly (partly back at 30 ms, bit-exact again by 500 ms)",
          "gain@30ms=" + fmt(g30) + " gain@500ms=" + fmt(gain[later]));

    float worstJump = 0.0f;
    for (std::size_t i = 1; i < gain.size(); ++i) worstJump = std::max(worstJump, std::fabs(gain[i] - gain[i - 1]));
    check(worstJump < 0.05f, "Limiter: gain never jumps (no clicks from the gain path)",
          "largest per-sample gain change=" + fmt(worstJump));
}

void gate_Limiter_RealtimeSafe() {
    hem::dsp::TruePeakLimiter lim;
    lim.prepare(kSr);
    auto l = sine(1000.0, 3.0, 48000);
    auto r = sine(500.0, 3.0, 48000);
    const auto before = threadAllocCounts();
    for (std::size_t off = 0; off < l.size(); off += 256)
        lim.process(l.data() + off, r.data() + off, std::min<std::size_t>(256, l.size() - off));
    lim.reset();
    const auto after = threadAllocCounts();
    check(after.allocs == before.allocs && after.frees == before.frees,
          "Limiter: process() and reset() never touch the heap",
          "allocs=" + std::to_string(after.allocs - before.allocs));
}

// --- Engine wiring ---------------------------------------------------------

std::shared_ptr<hem::SourceBuffer> sineSource(std::int64_t frames, float amp) {
    auto s = std::make_shared<hem::SourceBuffer>();
    s->sampleRate  = static_cast<int>(kSr);
    s->numChannels = 1;
    s->channels.assign(1, std::vector<float>(static_cast<std::size_t>(frames), amp));
    for (std::int64_t i = 0; i < frames; ++i)
        s->channels[0][static_cast<std::size_t>(i)] =
            amp * static_cast<float>(std::sin(2.0 * kPi * 1000.0 * static_cast<double>(i) / kSr));
    return s;
}

hem::ClipPlacement placeAt(std::int64_t length) {
    hem::ClipPlacement pl;
    pl.lengthSamples = length;
    return pl;
}

void clearPattern(hem::ui::EngineGlue& glue) {
    auto edit = glue.editBeatPattern();
    for (int lane = 0; lane < hem::midi::kDrumLanes; ++lane)
        for (auto& st : edit->row(static_cast<hem::midi::DrumLane>(lane)).steps)
            st.on = false;
}

void gate_Master_HotSignalIsLimitedNotClipped() {
    hem::ui::ParamBus   bus;
    hem::ui::EngineGlue glue{kSr};
    hem::audio::AudioIo io{kSr, 512, glue, bus};
    clearPattern(glue);
    auto& tl = glue.timeline();
    // Two tracks of a 1 kHz sine at 0.9 each, centred: about +2.1 dBFS on the bus.
    tl.addClipToTrack(tl.addTrack("A"), sineSource(96000, 0.9f), placeAt(96000));
    tl.addClipToTrack(tl.addTrack("B"), sineSource(96000, 0.9f), placeAt(96000));
    bus.fire(hem::ui::ParamId::TransportPlay);
    glue.sync(bus);
    std::vector<float> out(48000 * 2);
    const auto before = threadAllocCounts();
    io.process(nullptr, out.data(), 48000);
    const auto after = threadAllocCounts();

    std::size_t clipped = 0;
    std::vector<float> left(48000);
    for (std::size_t i = 0; i < 48000; ++i) {
        left[i] = out[2 * i];
        if (std::fabs(out[2 * i]) >= 0.99999f || std::fabs(out[2 * i + 1]) >= 0.99999f) ++clipped;
    }
    const float tp = truePeakBetween(left, 4800, 48000 - 64);
    check(clipped == 0 && toDb(tp) <= -1.0 + 0.1 && samplePeak(left) > 0.85f,
          "Master: a hot mix through the engine is limited to -1 dBTP, zero clipped samples (was hard-clipped)",
          "clipped=" + std::to_string(clipped) + " true peak=" + fmt(toDb(tp)) + " dBTP");
    check(thdN(left, 12000, 24000, 1000.0) < -40.0,
          "Master: the limited hot mix stays clean (THD+N under -40 dB)",
          "THD+N=" + fmt(thdN(left, 12000, 24000, 1000.0)) + " dB");
    check(after.allocs == before.allocs && after.frees == before.frees,
          "Master: limiter adds no heap activity to the audio callback");
}

void gate_Master_MonitorOnlyAttenuates() {
    hem::ui::ParamBus   bus;
    hem::ui::EngineGlue glue{kSr};
    hem::audio::AudioIo io{kSr, 512, glue, bus};
    clearPattern(glue);
    auto& tl = glue.timeline();
    tl.addClipToTrack(tl.addTrack("A"), sineSource(96000, 0.9f), placeAt(96000));
    tl.addClipToTrack(tl.addTrack("B"), sineSource(96000, 0.9f), placeAt(96000));
    const float def = bus.get(hem::ui::ParamId::Master_MonitorLevel);
    bus.fire(hem::ui::ParamId::TransportPlay);
    glue.sync(bus);
    std::vector<float> out(24000 * 2);
    io.process(nullptr, out.data(), 24000);
    const float full = samplePeak(out, 2 * 4800);
    bus.set(hem::ui::ParamId::Master_MonitorLevel, 0.5f);
    glue.sync(bus);
    io.process(nullptr, out.data(), 24000);
    const float half = samplePeak(out, 2 * 4800);
    check(def == 1.0f && full <= 0.8913f && std::fabs(half / full - 0.25f) < 0.01f,
          "Master: monitor level sits after the limiter, unity at default, only turns down (half turn = -12 dB)",
          "default=" + fmt(def) + " full=" + fmt(toDb(full)) + " dB half=" + fmt(toDb(half)) + " dB");
}

void gate_Bounce_StaysSampleAligned() {
    // A click at song sample 24000 must land at file sample 24000: the
    // bounce removes the limiter's delay.
    hem::ui::ParamBus   bus;
    hem::ui::EngineGlue glue{kSr};
    clearPattern(glue);
    auto src = std::make_shared<hem::SourceBuffer>();
    src->sampleRate  = static_cast<int>(kSr);
    src->numChannels = 1;
    src->channels.assign(1, std::vector<float>(48000, 0.0f));
    src->channels[0][24000] = 0.5f;
    auto& tl = glue.timeline();
    tl.addClipToTrack(tl.addTrack("Click"), src, placeAt(48000));
    const auto wav = hem::project::renderMix(glue, bus, 1.0);
    std::int64_t first = -1;
    for (std::size_t i = 0; i < wav.channels[0].size(); ++i)
        if (wav.channels[0][i] != 0.0f) { first = static_cast<std::int64_t>(i); break; }
    check(first == 24000 && wav.channels[0].size() == 48000,
          "Bounce: the limiter's look-ahead is compensated, audio lands on the exact song sample",
          "first sound at " + std::to_string(first) + ", length " + std::to_string(wav.channels[0].size()));
}

} // namespace

void runLimiterGates() {
    gate_Limiter_HoldsTheCeiling();
    gate_Limiter_CleanerThanAClip();
    gate_Limiter_TransparentBelowCeiling();
    gate_Limiter_LooksAheadAndReleases();
    gate_Limiter_RealtimeSafe();
    gate_Master_HotSignalIsLimitedNotClipped();
    gate_Master_MonitorOnlyAttenuates();
    gate_Bounce_StaysSampleAligned();
}

} // namespace hem::test
