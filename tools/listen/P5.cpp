#include "monitor.h"
#include "../../practice/delay/Delay.h"

static bool experiment()
{
    const size_t block = 127;
    const float feedback = .55f;
    const auto hit = probe(470, fs / 14);
    append(hit, false, fs / 2);
    Audio x(fs * 5 / 2), ring(fs / 4);
    std::copy(hit.begin(), hit.end(), x.begin());
    size_t pos = 0;
    for (size_t i = 0; i < x.size(); i += block)
    {
        const size_t length = std::min(block, x.size() - i);
        if (!processDelay(x.data() + i, length, ring.data(), ring.size(), pos, .75f, feedback))
            return false;
    }
    append(x);
    return true;
}
