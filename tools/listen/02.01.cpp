#include "monitor.h"
#include "../../labs/02.01-StereoView/StereoView.h"
static bool experiment()
{

    auto l = probe(220, fs * 2), r = probe(660, fs * 2);
    StereoView v;
    v.planar(l.data(), r.data(), l.size());
    if (v.size() != l.size())
        return false;
    v.slice(fs, fs).matrix(0, 1, 1, 0);
    Audio x(2 * l.size());
    for (size_t i = 0; i < l.size(); i++)
    {
        x[2 * i] = l[i];
        x[2 * i + 1] = r[i];
    }
    append(x, true);
    return true;
}
