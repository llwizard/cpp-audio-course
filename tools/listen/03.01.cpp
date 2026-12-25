#include "monitor.h"
#include "../../labs/03.01-Looper/Looper.h"
static bool experiment()
{

    Looper l;
    const int n = 24000;
    if (!l.prepare(n) || !l.start())
        return false;
    auto a = probe(220, 5400), b = probe(620, 5200);
    Audio out(8 * n);
    for (int i = 0; i < 4 * n; i++)
    {
        if (i == 2 * n)
            l.overdub(true);
        if (i == 3 * n)
            l.overdub(false);
        int j = i - 2 * n - 11000;
        float left = size_t(i) < a.size() ? a[i] : 0,
              right = j >= 0 && size_t(j) < b.size() ? b[j] : 0;
        l.tick(left, right);
        out[2 * i] = left;
        out[2 * i + 1] = right;
    }
    append(out, true);
    return true;
}
