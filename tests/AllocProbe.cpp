#include "AllocProbe.hpp"

#include <cstddef>
#include <cstdlib>
#include <new>

#ifdef _WIN32
#  include <malloc.h>
#endif

namespace {

thread_local std::uint64_t t_allocs = 0;
thread_local std::uint64_t t_frees  = 0;

void* plainAlloc(std::size_t n) noexcept {
    ++t_allocs;
    return std::malloc(n ? n : 1);
}

void plainFree(void* p) noexcept {
    if (!p) return;
    ++t_frees;
    std::free(p);
}

void* alignedAlloc(std::size_t n, std::size_t al) noexcept {
    ++t_allocs;
    if (n == 0) n = 1;
#ifdef _WIN32
    return _aligned_malloc(n, al);
#else
    const std::size_t rounded = (n + al - 1) / al * al;
    return std::aligned_alloc(al, rounded);
#endif
}

void alignedFree(void* p) noexcept {
    if (!p) return;
    ++t_frees;
#ifdef _WIN32
    _aligned_free(p);
#else
    std::free(p);
#endif
}

} // namespace

namespace hem::test {

AllocCounts threadAllocCounts() noexcept { return {t_allocs, t_frees}; }

} // namespace hem::test

void* operator new(std::size_t n) {
    if (void* p = plainAlloc(n)) return p;
    throw std::bad_alloc();
}
void* operator new[](std::size_t n) {
    if (void* p = plainAlloc(n)) return p;
    throw std::bad_alloc();
}
void* operator new(std::size_t n, const std::nothrow_t&) noexcept   { return plainAlloc(n); }
void* operator new[](std::size_t n, const std::nothrow_t&) noexcept { return plainAlloc(n); }

void operator delete(void* p) noexcept                            { plainFree(p); }
void operator delete[](void* p) noexcept                          { plainFree(p); }
void operator delete(void* p, std::size_t) noexcept               { plainFree(p); }
void operator delete[](void* p, std::size_t) noexcept             { plainFree(p); }
void operator delete(void* p, const std::nothrow_t&) noexcept     { plainFree(p); }
void operator delete[](void* p, const std::nothrow_t&) noexcept   { plainFree(p); }

void* operator new(std::size_t n, std::align_val_t al) {
    if (void* p = alignedAlloc(n, static_cast<std::size_t>(al))) return p;
    throw std::bad_alloc();
}
void* operator new[](std::size_t n, std::align_val_t al) {
    if (void* p = alignedAlloc(n, static_cast<std::size_t>(al))) return p;
    throw std::bad_alloc();
}
void* operator new(std::size_t n, std::align_val_t al, const std::nothrow_t&) noexcept {
    return alignedAlloc(n, static_cast<std::size_t>(al));
}
void* operator new[](std::size_t n, std::align_val_t al, const std::nothrow_t&) noexcept {
    return alignedAlloc(n, static_cast<std::size_t>(al));
}

void operator delete(void* p, std::align_val_t) noexcept                          { alignedFree(p); }
void operator delete[](void* p, std::align_val_t) noexcept                        { alignedFree(p); }
void operator delete(void* p, std::size_t, std::align_val_t) noexcept             { alignedFree(p); }
void operator delete[](void* p, std::size_t, std::align_val_t) noexcept           { alignedFree(p); }
void operator delete(void* p, std::align_val_t, const std::nothrow_t&) noexcept   { alignedFree(p); }
void operator delete[](void* p, std::align_val_t, const std::nothrow_t&) noexcept { alignedFree(p); }
