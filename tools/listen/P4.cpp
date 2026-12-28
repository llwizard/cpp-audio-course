#include "monitor.h"
#include "../../practice/crossfade/Crossfade.h"

static bool experiment()
{
    auto a = probe(310, fs), b = probe(590, fs);
    Audio y(a.size() + b.size());
    const size_t overlap = fs / 2;
    for (size_t k : {size_t(0), overlap})
    {
        size_t written = 0;
        if (!crossfade(a.data(), a.size(), b.data(), b.size(), k, y.data(), y.size(),
                       written) || written == 0 || written > y.size())
            return false;
        std::printf("Склейка %.3f с\n", double(written) / fs);
        append(Audio(y.begin(), y.begin() + written));
    }
    return true;
}
