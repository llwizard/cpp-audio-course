#include "monitor.h"
#include "../../practice/reverse/Reverse.h"

static bool experiment()
{
    Audio x(fs);
    double phase = 0;
    for (size_t i = 0; i < x.size(); ++i)
    {
        const double t = double(i) / fs;
        const double gain = std::min({1., t * 80, (1 - t) * 80});
        x[i] = float(.6 * gain * std::sin(phase));
        phase += tau * (180 + 660 * t) / fs;
    }
    append(x);
    if (!reverseRange(x.data(), x.size(), 0, x.size()))
        return false;
    append(x);
    return true;
}
