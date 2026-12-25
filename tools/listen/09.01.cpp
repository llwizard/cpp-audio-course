#include "monitor.h"
#include "../../labs/09.01-PingPong/PingPong.h"
static bool experiment()
{

    auto l = probe(520, 3600);
    l.resize(2 * fs);
    Audio r(l.size()), out(l.size() * 2);
    StereoView v;
    v.planar(l.data(), r.data(), l.size());
    PingPong p;
    if (!p.prepare(fs) || !p.set(220, .65f, .5f))
        return false;
    p.process(v);
    for (size_t i = 0; i < l.size(); ++i)
    {
        out[2 * i] = l[i];
        out[2 * i + 1] = r[i];
    }
    append(out, true);
    return true;
}
