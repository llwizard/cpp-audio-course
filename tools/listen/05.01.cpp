#include "monitor.h"
#include "../../labs/05.01-Osc/Osc.h"
static bool experiment()
{

    Osc o;
    if (!o.tune(fs, 220))
        return false;
    for (bool saw : {false, true})
    {
        Audio x(fs);
        o.reset(0);
        o.render(x.data(), x.size(), saw);
        append(x);
    }
    return true;
}
