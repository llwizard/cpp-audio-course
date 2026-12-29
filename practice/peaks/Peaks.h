#pragma once
#include <cstddef>

std::size_t findPeaks(const float* x, std::size_t n, float threshold,
                      std::size_t* indices, std::size_t capacity);
