#pragma once
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <new>
#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <thread>
#include <vector>
#include <type_traits>

// Считаем вызовы заменяемых операторов выделения в потоке теста.
static thread_local unsigned allocations;
static void* allocate(std::size_t n, std::size_t align)
{
    ++allocations;
    void* ptr = nullptr;
    if (posix_memalign(&ptr, align, n ? n : 1))
        std::abort();
    return ptr;
}
void* operator new(std::size_t n) { return allocate(n, alignof(std::max_align_t)); }
void* operator new[](std::size_t n) { return ::operator new(n); }
void* operator new(std::size_t n, std::align_val_t a) { return allocate(n, (std::size_t)a); }
void* operator new[](std::size_t n, std::align_val_t a) { return ::operator new(n, a); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete[](void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
void operator delete[](void* p, std::size_t) noexcept { std::free(p); }
void operator delete(void* p, std::align_val_t) noexcept { std::free(p); }
void operator delete[](void* p, std::align_val_t) noexcept { std::free(p); }
void operator delete(void* p, std::size_t, std::align_val_t) noexcept { std::free(p); }
void operator delete[](void* p, std::size_t, std::align_val_t) noexcept { std::free(p); }

static int total, passed;
static void test(const char* name, bool (*run)())
{
    ++total;
    std::printf("  · %s ", name);
    std::fflush(stdout);
    if (run())
    {
        ++passed;
        std::puts("✓");
    }
}
#define REQUIRE(...)                                                                         \
    do                                                                                       \
    {                                                                                        \
        if (!(__VA_ARGS__))                                                                  \
        {                                                                                    \
            std::printf("✗\n    %s:%d  %s\n", __FILE__, __LINE__, #__VA_ARGS__);             \
            return false;                                                                    \
        }                                                                                    \
    } while (false)
#define CLOSE(x, y, eps)                                                                     \
    do                                                                                       \
    {                                                                                        \
        double actual_ = (x), expected_ = (y);                                               \
        if (!(std::abs(actual_ - expected_) <= (eps)))                                       \
        {                                                                                    \
            std::printf("✗\n    %s:%d  %s → %.10g, ожидалось %.10g ± %.3g\n", __FILE__,      \
                        __LINE__, #x, actual_, expected_, double(eps));                      \
            return false;                                                                    \
        }                                                                                    \
    } while (false)
#define NEAR(x, y) CLOSE(x, y, 0.00001)
#define SIGNAL(x, ...)                                                                       \
    do                                                                                       \
    {                                                                                        \
        const double ref_[] = {__VA_ARGS__};                                                 \
        for (unsigned j_ = 0; j_ < sizeof(ref_) / sizeof(double); ++j_)                      \
        {                                                                                    \
            double v_ = (x)[j_];                                                             \
            if (!(std::abs(v_ - ref_[j_]) <= 1e-5))                                          \
            {                                                                                \
                std::printf("✗\n    %s:%d  %s[%u] → %.9g, ожидалось %.9g\n", __FILE__,       \
                            __LINE__, #x, j_, v_, ref_[j_]);                                 \
                return false;                                                                \
            }                                                                                \
        }                                                                                    \
    } while (false)
#define RT(...)                                                                              \
    do                                                                                       \
    {                                                                                        \
        unsigned before_ = allocations;                                                      \
        __VA_ARGS__;                                                                         \
        REQUIRE(allocations == before_);                                                     \
    } while (false)
static int summary()
{
    std::printf("  Пройдено %d из %d\n", passed, total);
    return passed == total && total ? 0 : 1;
}
