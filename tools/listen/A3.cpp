#include "monitor.h"
#include "../../labs/A3-Level/Level.h"
static bool experiment()
{
    Audio x(6000);
    for (size_t i = 0; i < x.size(); ++i)
        x[i] = float(.5 * std::cos(tau * 160 * i / fs));
    if (!normalize(x.data(), x.size(), .8f))
        return false;
    for (int i = 0; i < 4; i++)
        append(x);
    fadeEdges(x.data(), x.size(), 240, 240);
    for (int i = 0; i < 4; i++)
        append(x);
    std::printf("Пик %.3f\n", peakOf(x.data(), x.size()));
    return true;
}
