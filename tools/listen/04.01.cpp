#include "monitor.h"
#include "../../labs/04.01-Wave/Wave.h"
static bool experiment()
{

    auto x = probe(330);
    Clip c;
    Bytes bytes;
    if (!Wave::write({fs, 1, x}, bytes) || !Wave::read(bytes, c) ||
        c.samples.size() != x.size())
        return false;
    float err = 0;
    for (size_t i = 0; i < x.size(); ++i)
        err = std::max(err, std::abs(x[i] - c.samples[i]));
    std::printf("Максимальная ошибка %.8f\n", err);
    append(x);
    append(c.samples);
    return true;
}
