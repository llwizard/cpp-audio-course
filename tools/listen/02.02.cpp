#include "monitor.h"
#include "../../labs/02.02-Buffer/Buffer.h"
static bool experiment()
{

    Buffer b;
    auto x = probe(330);
    size_t n = x.size();
    if (!b.resize(n) || !b.view().at(0, 0))
        return false;
    std::copy(x.begin(), x.end(), b.view().at(0, 0));
    if (!b.resize(2 * n) || !b.view().at(1, n))
        return false;
    std::copy(x.begin(), x.end(), b.view().at(1, n));
    Audio out(4 * n);
    auto view = b.view();
    for (size_t i = 0; i < 2 * n; i++)
    {
        out[2 * i] = *view.at(0, i);
        out[2 * i + 1] = *view.at(1, i);
    }
    append(out, true);
    return true;
}
