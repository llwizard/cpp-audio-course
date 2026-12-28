#include "monitor.h"
#include "../../practice/trim/Trim.h"

static bool experiment()
{
    Audio x(fs * 2);
    auto a = probe(360, fs / 4), b = probe(680, fs / 4);
    std::copy(a.begin(), a.end(), x.begin() + fs / 2);
    std::copy(b.begin(), b.end(), x.begin() + fs);
    append(x);
    size_t n = x.size();
    if (!trimSilence(x.data(), n, .01f, 480) || !n || n > x.size())
        return false;
    std::printf("До %.3f с, после %.3f с\n", double(x.size()) / fs, double(n) / fs);
    x.resize(n);
    append(x);
    return true;
}
