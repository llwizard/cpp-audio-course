#include "Overlay.h"
#include "../../labs/A3-Level/Level.h"
#include <algorithm>
#include <cmath>

bool overlay(float* dst, std::size_t n, const float* src, std::size_t count,
             std::size_t start, std::size_t in, std::size_t out, float target)
{
    if (count > 0 && !src)
        return false;

    if (!std::isfinite(target))
        return false;

    if (start > n)
        return false;

    if (!dst && n > 0)
        return false;

    if (target < 0 || target > 1)
        return false;

    if (count == 0 || start == n)
        return true;

    std::size_t overlapLength = std::min(n - start, count);
    
    in = std::min(in, overlapLength);
    out = std::min(out, overlapLength);

    const float fadeInStep = getFadeStep(in);
    const float fadeOutStep = getFadeStep(out);

    for (std::size_t i = 0; i < overlapLength; i++)
    {
        float sample = src[i];
        std::size_t reverseIndex = overlapLength - 1 - i;

        if (i < in)
            sample *= static_cast<float>(i) * fadeInStep;

        if (reverseIndex < out)
            sample *= static_cast<float>(reverseIndex) * fadeOutStep;
        

        dst[start + i] += sample;
    }

    return normalize(dst, n, target);
}

float getFadeStep(std::size_t count)
{
    if (count == 0) {
        return 1.0f;
    }

    if (count == 1) {
        return 0.0f;
    }

    return 1.0f / static_cast<float>(count - 1);
}
