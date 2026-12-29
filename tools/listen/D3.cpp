#include "monitor.h"
#include "../../practice/interpolate/Interpolate.h"

static bool experiment()
{
    Audio table(8), rough(fs), smooth(fs);
    for (size_t i = 0; i < table.size(); ++i)
        table[i] = float(.6 * std::sin(tau * i / table.size()));
    for (size_t i = 0; i < smooth.size(); ++i)
    {
        double p = i * 440.0 * table.size() / fs;
        float gain = std::min({i, smooth.size() - 1 - i, size_t(240)}) / 240.f;
        rough[i] = table[size_t(p) % table.size()] * gain;
        smooth[i] = readLinear(table.data(), table.size(), p, true) * gain;
    }
    append(rough);
    append(smooth);
    return true;
}
