#include "monitor.h"
#include "../../labs/01.01-Pcm16/Pcm16.h"
static bool experiment()
{

    for (float gain : {1.f, 4.f})
    {
        auto x = probe(320);
        std::vector<int16_t> pcm(x.size());
        for (auto& v : x)
            v *= gain;
        if (!Pcm16::encode(x.data(), x.size(), pcm.data(), pcm.size()) ||
            !Pcm16::decode(pcm.data(), pcm.size(), x.data(), x.size()))
            return false;
        for (auto& v : x)
            v /= gain;
        append(x);
    }
    return true;
}
