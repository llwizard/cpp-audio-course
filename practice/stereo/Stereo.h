#pragma once
#include <cstddef>

bool interleave(const float* left, const float* right, std::size_t frames,
                float* dst, std::size_t capacity);

bool deinterleave(const float* src, std::size_t samples, float* left, float* right,
                  std::size_t capacity);
