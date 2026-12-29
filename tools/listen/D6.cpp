#include "monitor.h"
#include "../../practice/spectrum/Spectrum.h"

static bool experiment()
{
    constexpr size_t n = 4096, removeBin = 80;
    static_assert(removeBin > 0 && removeBin < n / 2);
    std::vector<Bin> data(n);
    Audio x(n * 10), y(x.size());
    for (size_t i = 0; i < n; ++i)
        data[i].re = .45 * std::sin(tau * i * 32 / n) + .35 * std::sin(tau * i * 80 / n);
    for (size_t i = 0; i < x.size(); ++i)
        x[i] = float(data[i % n].re);
    if (!fft(data.data(), n, false)) return false;
    for (size_t k = 1; k < n / 2; ++k)
    {
        double amp = 2 * std::hypot(data[k].re, data[k].im) / n;
        if (amp > .01)
            std::printf("k = %zu, %.1f Гц, амплитуда %.3f%s\n", k, double(fs)*k/n, amp,
                        k == removeBin ? " — убираем" : "");
    }
    data[removeBin] = data[n - removeBin] = {};
    if (!fft(data.data(), n, true)) return false;
    for (size_t i = 0; i < x.size(); ++i)
    {
        const float gain = std::min({i, x.size()-1-i, size_t(240)}) / 240.f;
        x[i] *= gain;
        y[i] = float(data[i % n].re) * gain;
    }
    append(x);
    append(y);
    return true;
}
