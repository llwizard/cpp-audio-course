#pragma once
#include <cstddef>

bool overlay(float* dst, std::size_t n, const float* src, std::size_t count,
             std::size_t start, std::size_t in, std::size_t out, float target);

float getFadeStep(std::size_t count);
