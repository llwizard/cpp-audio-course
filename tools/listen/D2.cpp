#include "monitor.h"
#include "../../practice/history/History.h"

static bool experiment()
{
    Audio x, ring(fs / 2), result(ring.size());
    for (double hz : {270., 640., 390.})
    {
        auto part = probe(hz, fs / 2);
        x.insert(x.end(), part.begin(), part.end());
    }
    const size_t block = 127;
    History h{ring.data(), ring.size(), 0, 0};
    for (size_t i = 0; i < x.size(); i += block)
        remember(h, x.data() + i, std::min(block, x.size() - i));
    if (copyRecent(h, result.data(), result.size()) != result.size())
        return false;
    append(x);
    append(result);
    return true;
}
