#include "monitor.h"
#include "../../practice/convolution/Convolution.h"

static bool experiment()
{
    auto x = probe(410, 1680);
    Audio ir(16801), result(x.size() + ir.size() - 1);
    ir[0] = 1;
    ir[7200] = .65f;
    ir[16800] = .35f;
    if (!convolve(x.data(), x.size(), ir.data(), ir.size(), result.data(), result.size()))
        return false;
    append(x, false, fs / 2);
    append(result);
    return true;
}
