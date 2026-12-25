#pragma once
#include <cstddef>

bool panMono(const float* src, std::size_t frames, float* dst, std::size_t capacity,
             double pan);
bool foldMono(const float* src, std::size_t frames, float* dst, std::size_t capacity);
