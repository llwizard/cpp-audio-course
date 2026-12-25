#include "monitor.h"
#include "../../labs/07.02-Delay/Delay.h"
static bool experiment()
{

    auto x = probe(440, 4200);
    x.resize(fs * 2);
    Delay d;
    if (!d.prepare(fs))
        return false;
    for (auto& v : x)
        v += d.tick(v, fs / 4, .58f);
    append(x);
    return true;
}
