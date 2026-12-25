#pragma once
#include <cstddef>

float sineAt(double phase);
bool writeSine(float* dst, std::size_t n, double rate, double hz, float amplitude,
               double& phase);
