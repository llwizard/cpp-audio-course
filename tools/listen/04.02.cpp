#include "monitor.h"
#include "../../labs/04.02-Master/Master.h"
static bool experiment()
{

    auto x = probe(440, fs);
    for (auto& v : x)
        v *= .25f;
    Clip c;
    Bytes bytes;
    if (!Wave::write({fs, 1, x}, bytes) || !Master::run(bytes, bytes, -3, 6000, 24000) ||
        !Wave::read(bytes, c))
        return false;
    append(x);
    append(c.samples);
    return true;
}
