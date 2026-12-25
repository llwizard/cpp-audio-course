#include "monitor.h"
#include "../../labs/A2-Sine/Sine.h"
static bool experiment()
{
    Audio a(fs * 2), b(a.size());
    double p = 0, q = 0;
    if (!writeSine(a.data(), a.size(), fs, 440, .45f, p) ||
        !writeSine(b.data(), b.size(), fs, 444, .45f, q))
        return false;
    append(a);
    for (size_t i = 0; i < a.size(); i++)
        a[i] += b[i];
    append(a);
    return true;
}
