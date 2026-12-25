#include "monitor.h"
#include "../../labs/A4-Stereo/Stereo.h"
static bool experiment()
{
    auto x = probe(400, 21600);
    Audio pair(x.size() * 2);
    for (double pan : {-1., 0., 1.})
    {
        if (!panMono(x.data(), x.size(), pair.data(), pair.size(), pan))
            return false;
        append(pair, true);
    }
    if (!panMono(x.data(), x.size(), pair.data(), pair.size(), 0))
        return false;
    for (size_t i = 1; i < pair.size(); i += 2)
        pair[i] *= -1;
    append(pair, true);
    if (!foldMono(pair.data(), x.size(), x.data(), x.size()))
        return false;
    for (size_t i = 0; i < x.size(); ++i)
        pair[2 * i] = pair[2 * i + 1] = x[i];
    append(pair, true);
    return true;
}
