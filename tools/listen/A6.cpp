#include "monitor.h"
#include "../../labs/A6-Hit/Hit.h"
static bool experiment()
{
    Audio click(650), x(2 * 14400);
    uint32_t seed = 123;
    for (size_t i = 0; i < click.size(); ++i)
    {
        seed = 1664525u * seed + 1013904223u;
        click[i] = float((seed / 2147483648. - 1) * std::exp(-double(i) / 120));
    }
    for (Hit h : {Hit{165, 42, 1, 0, 0}, Hit{165, 42, 1, .65f, 0},
                  Hit{165, 42, .35, .65f, -.5}, Hit{165, 42, 2, .65f, .5}})
    {
        if (!renderHit(x.data(), x.size() / 2, fs, h, click.data(), click.size()))
            return false;
        append(x, true, 14000);
    }
    return true;
}
