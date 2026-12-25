#include "monitor.h"
#include "../../labs/07.03-Compressor/Compressor.h"
static bool experiment()
{

    Audio x;
    for (float g : {.2f, 1.f, .2f, 1.f})
    {
        auto burst = probe(250, 14400);
        for (float v : burst)
            x.push_back(g * v);
    }
    append(x);
    auto r = x;
    StereoView v;
    v.planar(x.data(), r.data(), x.size());
    Compressor c;
    if (!c.configure(fs, -18, 6, 12, 80))
        return false;
    c.process(v);
    append(x);
    return true;
}
