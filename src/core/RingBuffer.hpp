#pragma once

#include <atomic>
#include <cstddef>
#include <vector>
#include <cstring>
#include <bit>

namespace hem {

// Lock-free single-producer / single-consumer ring buffer for float32 audio
// samples. Capacity is rounded up to the next power of two so indices can
// use a bit mask instead of modulo -- no divisions on the audio thread.
// Allocates only in the constructor and reset(); push()/pop() do no heap
// work, no locks, and no system calls.
class FloatRingBuffer {
public:
    FloatRingBuffer() = default;
    explicit FloatRingBuffer(std::size_t minCapacity) { reset(minCapacity); }

    FloatRingBuffer(const FloatRingBuffer&)            = delete;
    FloatRingBuffer& operator=(const FloatRingBuffer&) = delete;

    void reset(std::size_t minCapacity) {
        std::size_t cap = 2;
        while (cap < minCapacity) cap <<= 1;
        buffer_.assign(cap, 0.0f);
        mask_ = cap - 1;
        head_.store(0, std::memory_order_relaxed);
        tail_.store(0, std::memory_order_relaxed);
    }

    std::size_t capacity() const noexcept { return buffer_.size(); }

    std::size_t sizeApprox() const noexcept {
        const auto h = head_.load(std::memory_order_acquire);
        const auto t = tail_.load(std::memory_order_acquire);
        return h - t;
    }

    bool empty() const noexcept { return sizeApprox() == 0; }
    bool full()  const noexcept { return sizeApprox() == capacity(); }

    // Push a block of samples. Returns the count actually written.
    std::size_t push(const float* src, std::size_t count) noexcept {
        const auto h = head_.load(std::memory_order_relaxed);
        const auto t = tail_.load(std::memory_order_acquire);
        const std::size_t free = capacity() - (h - t);
        const std::size_t n    = (count < free) ? count : free;
        for (std::size_t i = 0; i < n; ++i)
            buffer_[(h + i) & mask_] = src[i];
        head_.store(h + n, std::memory_order_release);
        return n;
    }

    // Pop into dst. Returns the count actually read.
    std::size_t pop(float* dst, std::size_t count) noexcept {
        const auto t = tail_.load(std::memory_order_relaxed);
        const auto h = head_.load(std::memory_order_acquire);
        const std::size_t avail = h - t;
        const std::size_t n     = (count < avail) ? count : avail;
        for (std::size_t i = 0; i < n; ++i)
            dst[i] = buffer_[(t + i) & mask_];
        tail_.store(t + n, std::memory_order_release);
        return n;
    }

private:
    std::vector<float>       buffer_;
    std::size_t              mask_ = 0;
    std::atomic<std::size_t> head_{0};
    std::atomic<std::size_t> tail_{0};
};

} // namespace hem
