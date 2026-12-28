#pragma once
#include <cstddef>

bool crossfade(const float* a, std::size_t na, const float* b, std::size_t nb,
               std::size_t overlap, float* dst, std::size_t capacity, std::size_t& written);
