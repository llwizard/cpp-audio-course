#include "Beats.h"
#include "../../labs/A2-Sine/Sine.h"
#include <cmath>

bool mixTones(float* dst, std::size_t capacity, std::size_t n, double rate, double hzA,
              double hzB, float amplitude, double& phaseA, double& phaseB)
{
    if (n > capacity || (n > 0 && dst == nullptr))
        return false;

    if (!std::isfinite(rate) || !std::isfinite(amplitude))
        return false;

    if (rate <= 0)
        return false;

    if (hzB < 0 || hzB >= rate / 2 || !std::isfinite(hzB) || !std::isfinite(phaseB))
        return false;

    if (hzA < 0 || hzA >= rate / 2 || !std::isfinite(hzA) || !std::isfinite(phaseA))
        return false;

    if (amplitude < 0 || amplitude > 0.5)
        return false;

    if (n == 0)
        return true;

    phaseA -= std::floor(phaseA);
    phaseB -= std::floor(phaseB);

    double phaseAStep = hzA / rate;
    double phaseBStep = hzB / rate;

    for (std::size_t i = 0; i < n; i++)
    {
        float sinAtValueA = sineAt(phaseA);
        float sinAtValueB = sineAt(phaseB);

        dst[i] = (sinAtValueA + sinAtValueB) * amplitude;

        phaseA += phaseAStep;
        phaseB += phaseBStep;

        if (phaseA >= 1)
            phaseA -= 1;

        if (phaseB >= 1)
            phaseB -= 1;
    }

    return true;
}
