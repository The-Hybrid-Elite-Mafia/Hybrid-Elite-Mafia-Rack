#pragma once

#include <cstddef>
#include <complex>
#include <vector>

namespace hem::dsp {

// Radix-2 iterative Cooley-Tukey FFT. Preallocates twiddle tables so
// transform() runs with no heap allocations. Size must be a power of 2.
class Fft {
public:
    Fft() = default;
    explicit Fft(std::size_t size) { init(size); }

    void init(std::size_t size);
    std::size_t size() const noexcept { return size_; }

    // In-place forward transform.
    void forward(std::complex<float>* data) const noexcept;
    // In-place inverse transform, scaled by 1/N.
    void inverse(std::complex<float>* data) const noexcept;

    // Convenience: real-input forward FFT. input[0..N-1] -> output[0..N-1]
    // complex. output must have capacity N.
    void forwardReal(const float* input, std::complex<float>* output) const;

private:
    void transformInPlace(std::complex<float>* data, bool inverse) const noexcept;

    std::size_t size_ = 0;
    std::vector<std::complex<float>> twiddlesFwd_{};
    std::vector<std::complex<float>> twiddlesInv_{};
    std::vector<std::size_t>         bitReverse_{};
};

} // namespace hem::dsp
