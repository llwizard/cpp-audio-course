#pragma once
#include <cstddef>

float peakOf(const float* x, std::size_t n);
bool normalize(float* x, std::size_t n, float target);
void fadeIn(float* x, std::size_t n, std::size_t in);
void fadeOut(float* x, std::size_t n, std::size_t out);
void fadeEdges(float* x, std::size_t n, std::size_t in, std::size_t out);
