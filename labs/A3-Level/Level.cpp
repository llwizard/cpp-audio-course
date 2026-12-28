#include "Level.h"
#include <algorithm>
#include <cmath>
#include <numbers>

float peakOf(const float* x, std::size_t n)
{
    if (x == nullptr || n == 0)
    {
        return 0.0f;
    }

    float peakValue = 0.0f;

    for (std::size_t i = 0; i < n; i++)
    {
        peakValue = std::max(std::abs(x[i]), peakValue);
    }

    return peakValue;
}

bool normalize(float* x, std::size_t n, float target)
{
    if (x == nullptr && n > 0)
    {
        return false;
    }

    if (target < 0 || target > 1)
        return false;

    if (!std::isfinite(target))
        return false;

    float peak = peakOf(x, n);

    if (peak == 0.0f)
        return true;

    double gain = static_cast<double>(target) / peak;

    for (std::size_t i = 0; i < n; i++)
    {
        x[i] *= gain;
    }

    return true;
}

void fadeEdges(float* x, std::size_t n, std::size_t in, std::size_t out) 
{
    fadeIn(x, n, in);
    fadeOut(x, n, out); 
}

void fadeIn(float* x, std::size_t n, std::size_t in)
{
    if (!x || n == 0 || in == 0)
        return;

    in = std::min(in, n); // if in > n. Example: 100 samples fade, length 5 sample;

    if (in == 1)
    {
        x[0] = 0.0f;
        return;
    }

    const float fadeInStep = 1.0f / static_cast<float>(in - 1);

    for (std::size_t i = 0; i < in; i++)
    {
        x[i] *= static_cast<float>(i) * fadeInStep; // calculate gain and multiple
    }
}

void fadeOut(float* x, std::size_t n, std::size_t out)
{
    if (!x || n == 0 || out == 0)
        return;

    out = std::min(out, n);

    if (out == 1)
    {
        x[n - 1] = 0.0f;
        return;
    }

    const float fadeOutStep = 1.0f / static_cast<float>(out - 1);

    for (std::size_t i = 0; i < out; i++)
    {
        x[n - 1 - i] *= static_cast<float>(i) * fadeOutStep;
    }
}
