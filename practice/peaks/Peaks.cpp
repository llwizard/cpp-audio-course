#include "Peaks.h"
#include <algorithm>
#include <cmath>

std::size_t findPeaks(const float* x, std::size_t n, float threshold,
                      std::size_t* indices, std::size_t capacity)
{
    if (!std::isfinite(threshold) || threshold < 0)
        return 0;

    if (n == 0)
        return 0;

    if (x == nullptr)
        return 0;

    if (capacity > 0 && indices == nullptr)
        return 0;

    std::size_t peaksCount = 0;

    for (std::size_t i = 1; i + 1 < n; i++)
    {
        const float left = std::abs(x[i - 1]);
        const float current = std::abs(x[i]);
        const float right = std::abs(x[i + 1]);

        if (current >= threshold && current > left && current > right)
        {
            if (peaksCount < capacity)
            {
                indices[peaksCount] = i;    
            }

            peaksCount++;
        }
    }

    return peaksCount;
}
