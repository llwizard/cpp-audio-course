#include "monitor.h"
#include "../../labs/06.01-Envelope/Envelope.h"
static bool experiment()
{

    for (int attack : {96, 14400})
    {
        Envelope e;
        e.configure(attack, 7000, .5f, 16000);
        e.on();
        auto x = probe(260, fs);
        e.process(x.data(), 30000);
        e.off();
        e.process(x.data() + 30000, x.size() - 30000);
        append(x);
    }
    return true;
}
