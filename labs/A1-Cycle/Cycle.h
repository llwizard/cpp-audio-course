#pragma once
#include <cstddef>

double toneHz(unsigned rate, std::size_t period);
std::size_t repeatCycle(const float* table, std::size_t period, std::size_t start, float* dst,
                        std::size_t n);
