#pragma once

#include "dsp/Biquad.hpp"

namespace hem::dsp {

// Per-channel 4-band parametric EQ used by every mixer strip:
//   LF  low shelf   @ 120 Hz
//   LMF peak        @ 500 Hz  (Q 1.0)
//   HMF peak        @ 2.5 kHz (Q 1.0)
//   HF  high shelf  @ 8 kHz
//
// Two biquads per band (one per stereo side). At 0 dB on every band the
// EQ reports active()==false and the caller skips it entirely, so a
// channel with a flat EQ is bit-identical to no EQ. Coefficients are
// recomputed only when a band's gain actually changes, so calling set()
// every block with unchanged values costs nothing.
//
// Threading: owned and used by the audio thread only. No allocation, no
// locks in set()/processStereo().
class ChannelEq {
public:
    void setSampleRate(double sr) noexcept {
        sr_ = (sr > 0.0) ? sr : 48000.0;
        for (int c = 0; c < 2; ++c) {
            bLf_[c].setSampleRate(sr_);
            bLmf_[c].setSampleRate(sr_);
            bHmf_[c].setSampleRate(sr_);
            bHf_[c].setSampleRate(sr_);
        }
        applyAll();
    }

    // Gains in dB for the four bands (−15..+15 at the UI). Recomputes
    // coefficients only on a real change.
    void set(float hfDb, float hmfDb, float lmfDb, float lfDb) noexcept {
        if (hfDb == hf_ && hmfDb == hmf_ && lmfDb == lmf_ && lfDb == lf_)
            return;
        hf_  = hfDb;
        hmf_ = hmfDb;
        lmf_ = lmfDb;
        lf_  = lfDb;
        applyAll();
    }

    // True when at least one band departs from 0 dB.
    bool active() const noexcept {
        return hf_ != 0.0f || hmf_ != 0.0f || lmf_ != 0.0f || lf_ != 0.0f;
    }

    void reset() noexcept {
        for (int c = 0; c < 2; ++c) {
            bLf_[c].reset();
            bLmf_[c].reset();
            bHmf_[c].reset();
            bHf_[c].reset();
        }
    }

    // In-place, one stereo frame. Band order LF -> LMF -> HMF -> HF.
    void processStereo(float& l, float& r) noexcept {
        l = bHf_[0].process(bHmf_[0].process(bLmf_[0].process(bLf_[0].process(l))));
        r = bHf_[1].process(bHmf_[1].process(bLmf_[1].process(bLf_[1].process(r))));
    }

private:
    void applyAll() noexcept {
        for (int c = 0; c < 2; ++c) {
            bLf_[c].set(BiquadMode::LowShelf,  120.0f,  0.707f, lf_);
            bLmf_[c].set(BiquadMode::Peak,     500.0f,  1.0f,   lmf_);
            bHmf_[c].set(BiquadMode::Peak,    2500.0f,  1.0f,   hmf_);
            bHf_[c].set(BiquadMode::HighShelf, 8000.0f, 0.707f, hf_);
        }
    }

    double sr_   = 48000.0;
    float  hf_   = 0.0f;
    float  hmf_  = 0.0f;
    float  lmf_  = 0.0f;
    float  lf_   = 0.0f;
    Biquad bLf_[2]{};
    Biquad bLmf_[2]{};
    Biquad bHmf_[2]{};
    Biquad bHf_[2]{};
};

} // namespace hem::dsp
