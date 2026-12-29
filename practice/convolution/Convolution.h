#pragma once
#include <cstddef>

bool convolve(const float* x, std::size_t n, const float* ir, std::size_t taps,
              float* dst, std::size_t capacity);
