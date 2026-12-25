#include "monitor.h"
#include "../../labs/01.02-Meter/Meter.h"
static bool experiment()
{

    for (int i = 0; i < 2; ++i)
    {
        auto x = probe(300, fs);
        if (i)
            for (size_t j = 0; j < x.size(); j++)
                if (j % 12000 >= 2400)
                    x[j] = 0;
        Meter m;
        for (size_t j = 0; j < x.size(); j += 128)
            m.push(x.data() + j, std::min<size_t>(128, x.size() - j));
        if (m.count() != x.size())
            return false;
        std::printf("Пик %.3f, RMS %.3f, %.2f дБ\n", double(m.peak()), double(m.rms()),
                    double(m.rmsDb()));
        append(x);
    }
    return true;
}
