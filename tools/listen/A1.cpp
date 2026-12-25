#include "monitor.h"
#include "../../labs/A1-Cycle/Cycle.h"
static bool experiment()
{
    // У всех фрагментов одинаковая длительность. Меняем только период и амплитуду.
    auto tone = [](size_t period, float amplitude)
    {
        Audio table(period), x(36000);
        for (size_t i = 0; i < period; i++)
            table[i] = float(amplitude * std::sin(tau * i / period));
        size_t start = 0;
        for (size_t i = 0; i < x.size(); i += 127)
            start = repeatCycle(table.data(), period, start, x.data() + i,
                                std::min<size_t>(127, x.size() - i));
        std::printf("%zu точек · %.2f Гц · амплитуда %.2f\n", period, toneHz(fs, period),
                    amplitude);
        append(x);
    };
    tone(96, .7f);
    tone(96, .2f);
    tone(48, .7f);
    return true;
}
