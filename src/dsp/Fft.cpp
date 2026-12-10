#include "dsp/Fft.hpp"

#include <cassert>
#include <cmath>
#include <numbers>

namespace hem::dsp {

namespace {

[[maybe_unused]] bool isPow2(std::size_t n) noexcept { return n != 0 && (n & (n - 1)) == 0; }

std::size_t bitReverseIndex(std::size_t x, int bits) noexcept {
    std::size_t r = 0;
    for (int i = 0; i < bits; ++i) {
        r = (r << 1) | (x & 1u);
        x >>= 1;
    }
    return r;
}

} // namespace

void Fft::init(std::size_t size) {
    assert(isPow2(size) && "FFT size must be a power of two");
    size_ = size;

    const int bits = static_cast<int>(std::log2(static_cast<double>(size)));
    bitReverse_.assign(size, 0);
    for (std::size_t i = 0; i < size; ++i)
        bitReverse_[i] = bitReverseIndex(i, bits);

    twiddlesFwd_.assign(size / 2, {});
    twiddlesInv_.assign(size / 2, {});
    const double twoPi = 2.0 * std::numbers::pi_v<double>;
    for (std::size_t k = 0; k < size / 2; ++k) {
        const double angle = -twoPi * static_cast<double>(k) / static_cast<double>(size);
        twiddlesFwd_[k] = { static_cast<float>(std::cos(angle)),
                            static_cast<float>(std::sin(angle)) };
        twiddlesInv_[k] = { twiddlesFwd_[k].real(), -twiddlesFwd_[k].imag() };
    }
}

void Fft::transformInPlace(std::complex<float>* data, bool inverse) const noexcept {
    for (std::size_t i = 0; i < size_; ++i) {
        const std::size_t j = bitReverse_[i];
        if (i < j) std::swap(data[i], data[j]);
    }
    const auto& tw = inverse ? twiddlesInv_ : twiddlesFwd_;

    for (std::size_t len = 2; len <= size_; len <<= 1) {
        const std::size_t half   = len >> 1;
        const std::size_t stride = size_ / len;
        for (std::size_t i = 0; i < size_; i += len) {
            for (std::size_t k = 0; k < half; ++k) {
                const auto u = data[i + k];
                const auto v = data[i + k + half] * tw[k * stride];
                data[i + k]        = u + v;
                data[i + k + half] = u - v;
            }
        }
    }

    if (inverse) {
        const float scale = 1.0f / static_cast<float>(size_);
        for (std::size_t i = 0; i < size_; ++i) data[i] *= scale;
    }
}

void Fft::forward(std::complex<float>* data) const noexcept {
    transformInPlace(data, false);
}

void Fft::inverse(std::complex<float>* data) const noexcept {
    transformInPlace(data, true);
}

void Fft::forwardReal(const float* input, std::complex<float>* output) const {
    for (std::size_t i = 0; i < size_; ++i)
        output[i] = { input[i], 0.0f };
    forward(output);
}

} // namespace hem::dsp
