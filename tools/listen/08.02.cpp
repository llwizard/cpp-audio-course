#include "monitor.h"
#include "../../labs/08.02-Automation/Automation.h"
static bool experiment()
{

    Queue q;
    if (!q.push({16000, .05f}) || !q.push({32000, 1.f}))
        return false;
    auto x = probe(330, fs), r = x;
    StereoView v;
    v.planar(x.data(), r.data(), x.size());
    Automation a;
    for (size_t i = 0; i < x.size(); i += 127)
        a.process(v.slice(i, std::min<size_t>(127, x.size() - i)), q);
    append(x);
    return true;
}
