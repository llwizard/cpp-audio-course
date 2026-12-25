#include "monitor.h"
#include "../../labs/01.03-Ramp/Ramp.h"
static bool experiment()
{

    for (int steps : {0, 12000})
    {
        auto x = probe(203, fs);
        Ramp g;
        for (size_t i = 0; i < x.size(); i += 128)
        {
            if (i == 12032)
                g.target(.1f, steps);
            if (i == 30080)
                g.target(1, steps);
            g.process(x.data() + i, std::min<size_t>(128, x.size() - i));
        }
        append(x);
    }
    return true;
}
