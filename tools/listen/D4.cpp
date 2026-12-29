#include "monitor.h"
#include "../../practice/average/Average.h"

static bool experiment()
{
    auto x = probe(300, fs), high = probe(3000, fs);
    Audio y(x.size());
    const size_t window = 16;
    for (size_t i = 0; i < x.size(); ++i)
        x[i] = (x[i] + high[i]) * .5f;
    if (!movingAverage(x.data(), x.size(), window, y.data()))
        return false;
    append(x);
    append(y);
    return true;
}
