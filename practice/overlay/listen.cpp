#include "Overlay.h"
#include "../../labs/A2-Sine/Sine.h"
#include "../../labs/A3-Level/Level.h"
#include "../../tools/listen/monitor.h"

static bool experiment()
{
    Audio base(4 * fs), layer(2 * fs);
    double a = 0, b = 0;
    if (!writeSine(base.data(), base.size(), fs, 440, .65f, a) ||
        !writeSine(layer.data(), layer.size(), fs, 444, .65f, b))
        return false;
    fadeEdges(base.data(), base.size(), 240, 240);
    if (!overlay(base.data(), base.size(), layer.data(), layer.size(), fs, 2400, 2400, .8f))
        return false;
    append(base);
    return true;
}
