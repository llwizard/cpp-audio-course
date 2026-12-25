#include "monitor.h"
#include "../../labs/08.01-Queue/Queue.h"
static bool experiment()
{

    Queue q;
    if (!q.push({16000, .1f}) || !q.push({32000, 1.f}))
        return false;
    auto x = probe(330, fs);
    float gain = 1;
    for (size_t i = 0; i < x.size(); ++i)
    {
        Event e{};
        if (q.peek(e) && e.frame == i)
        {
            if (!q.pop(e))
                return false;
            gain = e.gain;
        }
        x[i] *= gain;
    }
    append(x);
    return true;
}
