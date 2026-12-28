#include "Cycle.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <iostream>

double toneHz(unsigned rate, std::size_t period)
{
    if (rate == 0 || period == 0) {
        return 0;
    }

    return static_cast<double>(rate) / period;
}

std::size_t repeatCycle(const float* table, std::size_t period, std::size_t start, float* dst,
                        std::size_t n)
{
    if (period == 0 || table == nullptr || (n > 0 && dst == nullptr)) {
        return 0;
    }

    std::size_t currentIndex = start % period;

    for (std::size_t i = 0; i < n; i++) {
        dst[i] = table[currentIndex];

        currentIndex++;

        if (currentIndex == period) {
            currentIndex = 0;
        }
    }

    return currentIndex;
}
