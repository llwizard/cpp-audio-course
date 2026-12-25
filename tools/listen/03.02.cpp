#include "monitor.h"
#include "../../labs/03.02-Mixer/Mixer.h"
static bool experiment()
{

    auto a = probe(250), b = probe(650);
    Mixer m;
    for (int pass = 0; pass < 3; ++pass)
    {
        Audio out(2 * a.size());
        StereoView v;
        v.packed(out.data(), a.size());
        if (!m.config(0, .65f, pass ? -1 : 0, false) ||
            !m.config(1, .65f, pass ? 1 : 0, pass == 2))
            return false;
        if (!m.send(0, a.data(), a.size()) || !m.send(1, b.data(), b.size()))
            return false;
        m.mix(v);
        append(out, true);
    }
    return true;
}
