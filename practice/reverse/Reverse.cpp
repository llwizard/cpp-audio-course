#include "Reverse.h"
#include <algorithm>
#include <cmath>

bool reverseRange(float* x, std::size_t n, std::size_t start, std::size_t count)
{
    if (start > n) 
        return false;

    if (n > 0 && !x)
        return false;

    std::size_t overlapLength = std::min(n - start, count);

    for (std::size_t i = 0; i < overlapLength / 2; i++) {
        std::size_t reverseIndex = overlapLength + start - 1 - i;
        float tmpValue = x[start + i];
        x[start + i] = x[reverseIndex];
        x[reverseIndex] = tmpValue;
    }

    return true;
}
