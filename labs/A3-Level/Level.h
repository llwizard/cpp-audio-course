#pragma once
#include <cstddef>

float peakOf(const float* x, std::size_t n);
bool normalize(float* x, std::size_t n, float target);
void fadeEdges(float* x, std::size_t n, std::size_t in, std::size_t out);
