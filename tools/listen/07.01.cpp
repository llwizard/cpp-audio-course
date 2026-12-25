#include "monitor.h"
#include "../../labs/07.01-LowPass/LowPass.h"
static bool experiment()
{

    auto x = probe(220), hi = probe(3000);
    for (size_t i = 0; i < x.size(); i++)
        x[i] = .6f * x[i] + .35f * hi[i];
    append(x);
    LowPass f;
    if (!f.set(fs, 350))
        return false;
    f.process(x.data(), x.size());
    append(x);
    return true;
}
