#include "Beats.h"
#include "../../tools/listen/monitor.h"
#include "../../labs/A2-Sine/Sine.h"

static bool experiment()
{
    Audio x(2 * fs);
    double a = 0, b = 0;
    if (!writeSine(x.data(), x.size(), fs, 440, .45f, a))
        return false;
    append(x);
    a = 0;
    if (!mixTones(x.data(), x.size(), x.size(), fs, 440, 444, .45f, a, b))
        return false;
    append(x);
    return true;
}
