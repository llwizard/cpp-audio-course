#include "monitor.h"
#include "../../practice/peaks/Peaks.h"

static bool experiment()
{
    Audio envelope(fs), x(fs), marks(fs);
    const float threshold = .5f;
    for (int center : {7200, 21600, 36000})
        for (int j = -2400; j <= 2400; ++j)
            envelope[center + j] = (center == 21600 ? .3f : .85f) * (1 - std::abs(j) / 2400.f);
    for (size_t i = 0; i < x.size(); ++i)
        x[i] = envelope[i] * std::sin(tau * 230 * i / fs);
    size_t ids[3] = {};
    auto count = findPeaks(envelope.data(), envelope.size(), threshold, ids, 3);
    auto marker = probe(900, 2400);
    if (count > 3)
        return false;
    for (size_t i = 0; i < count; ++i)
    {
        if (ids[i] > marks.size() - marker.size())
            return false;
        std::copy(marker.begin(), marker.end(), marks.begin() + ids[i]);
        std::printf("Пик %zu на %.3f с\n", ids[i], double(ids[i]) / fs);
    }
    append(x);
    append(marks);
    return true;
}
