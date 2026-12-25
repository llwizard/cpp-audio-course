#include "monitor.h"
#include "../../labs/06.02-Synth/Synth.h"
static bool experiment()
{

    for (int count : {1, 2})
    {
        Synth s;
        if (!s.prepare(fs, 300, 8000) || !s.noteOn(57, 1))
            return false;
        if (count == 2 && !s.noteOn(69, .8f))
            return false;
        Audio x(fs);
        s.render(x.data(), 18000);
        s.noteOff(69);
        s.render(x.data() + 18000, 18000);
        s.noteOff(57);
        s.render(x.data() + 36000, 12000);
        append(x);
    }
    return true;
}
