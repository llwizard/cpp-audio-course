#pragma once
#include <cstddef>

bool mixTones(float* dst, std::size_t capacity, std::size_t n, double rate,
              double hzA, double hzB, float amplitude, double& phaseA, double& phaseB);
