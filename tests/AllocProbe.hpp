#pragma once

#include <cstdint>

namespace hem::test {

struct AllocCounts {
    std::uint64_t allocs = 0;
    std::uint64_t frees  = 0;
};

// Heap activity (operator new / operator delete, every form) performed by
// the calling thread since it started. AllocProbe.cpp replaces the global
// allocation functions for the whole test binary to maintain these.
AllocCounts threadAllocCounts() noexcept;

} // namespace hem::test
