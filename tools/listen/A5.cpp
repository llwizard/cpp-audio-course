#include "monitor.h"
#include "../../labs/A5-Playback/Playback.h"
static bool experiment()
{
    auto x = probe(330, fs);
    for (double step : {1., 2., .5})
    {
        Playback s;
        if (!setSpeed(s, step, false))
            return false;
        Audio y(size_t(fs / step));
        for (size_t i = 0; i < y.size(); i += 128)
            playBlock(s, x.data(), x.size(), y.data() + i,
                      std::min<size_t>(128, y.size() - i));
        append(y);
    }
    return true;
}
