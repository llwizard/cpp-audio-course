#include "Sine.h"
#include <algorithm>
#include <cmath>
#include <numbers>

float sineAt(double phase) { return std::sin(phase * 2.0 * std::numbers::pi); }

bool writeSine(float* dst, std::size_t n, double rate, double hz, float amplitude,
               double& phase)
{
    if (rate <= 0 || hz >= rate / 2 || hz < 0 || amplitude > 1 || amplitude < 0)
    {
        return false;
    }

    if (!std::isfinite(rate) || !std::isfinite(hz) || !std::isfinite(amplitude) ||
        !std::isfinite(phase))
    {
        return false;
    }

    if (n > 0 && dst == nullptr)
    {
        return false;
    }

    if (n == 0)
    {
        return true;
    }

    phase -= std::floor(phase);

    double phaseStep = hz / rate;

    for (std::size_t i = 0; i < n; i++)
    {
        float sineAtValue = sineAt(phase);
        dst[i] = sineAtValue * amplitude;
        phase += phaseStep;

        if (phase >= 1)
        {
            phase -= 1;
        }
    }

    return true;
}
