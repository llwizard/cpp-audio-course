#include "../practice/simd/Simd.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <vector>

using Mixer = bool (*)(float*, const float*, std::size_t, float);

static bool plain(float* dst, const float* src, size_t n, float gain)
{
    if (!std::isfinite(gain) || std::abs(gain) > 2 || (n && (!src || !dst)))
        return false;
    for (size_t i = 0; i < n; ++i)
        dst[i] += gain * src[i];
    return true;
}

static double measure(Mixer fn, size_t n)
{
    std::vector<float> x(n, 0), src(n);
    for (size_t i = 0; i < n; ++i) src[i] = float(std::sin(i * .067));
    const size_t repeats = 2 * (1'000'000 / n) + 1;
    std::array<double, 7> times{};
    for (double& t : times)
    {
        std::fill(x.begin(), x.end(), 0.f);
        const auto start = std::chrono::steady_clock::now();
        for (size_t k = 0; k < repeats; ++k)
            if (!fn(x.data(), src.data(), n, k % 2 ? -.5f : .5f)) return -1;
        const auto end = std::chrono::steady_clock::now();
        for (size_t i = 0; i < n; ++i)
            if (!(std::abs(x[i] - .5f * src[i]) < 1e-6f)) return -1;
        t = std::chrono::duration<double, std::nano>(end - start).count() / (n * repeats);
    }
    std::sort(times.begin(), times.end());
    return times[times.size()/2];
}

int main()
{
    for (size_t n : {127, 4096})
    {
        double base = measure(plain, n), own = measure(mix4, n);
        if (base <= 0 || own <= 0)
        {
            std::puts("Проверь результат mix4 и код возврата.");
            return 1;
        }
        std::printf("%zu сэмплов · медиана 7 замеров · цикл %.3f, mix4 %.3f нс/сэмпл\n",
                    n, base, own);
    }
}
