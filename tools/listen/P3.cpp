#include "monitor.h"
#include "../../practice/stereo/Stereo.h"

static bool experiment()
{
    const size_t n = fs;
    auto low = probe(260, n), high = probe(730, n);
    Audio pair(n * 2), left(n), right(n);
    if (!interleave(low.data(), high.data(), n, pair.data(), pair.size()))
        return false;
    append(pair, true);
    if (!deinterleave(pair.data(), pair.size(), left.data(), right.data(), n) ||
        !interleave(right.data(), left.data(), n, pair.data(), pair.size()))
        return false;
    append(pair, true);
    return true;
}
