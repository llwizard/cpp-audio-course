#include "Trim.h"
#include <algorithm>
#include <cmath>
#include <cstring>

bool trimSilence(float* x, std::size_t& n, float threshold, std::size_t margin)
{    
    if (!std::isfinite(threshold) || threshold < 0 || threshold > 1)
        return false;

    if (n == 0)
        return true;

    if (x == nullptr)
        return false;

    std::size_t startSoundIndex = n;
    std::size_t endSoundIndex = n;

    for (std::size_t i = 0; i < n; i++)
    {
        if (std::abs(x[i]) > threshold)
        {
            startSoundIndex = i;
            break;
        }
    }

    if (startSoundIndex == n)
    {
        std::fill_n(x, n, 0);
        n = 0;
        return true;
    }

    for (std::size_t i = 0; i < n; i++)
    {
        std::size_t reverseIndex = n - 1 - i;
        if (std::abs(x[reverseIndex]) > threshold)
        {
            endSoundIndex = reverseIndex;
            break;
        }
    }

    startSoundIndex -= std::min(margin, startSoundIndex);
    endSoundIndex += std::min(margin, n - 1 - endSoundIndex);

    std::size_t newLength = endSoundIndex - startSoundIndex + 1;

    std::memmove(x, x + startSoundIndex, newLength * sizeof(float));
    std::fill_n(x + newLength, n - newLength, 0.0f);

    n = newLength;

    return true;
}
