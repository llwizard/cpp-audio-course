#pragma once
#include <cstddef>

bool processDelay(float* x, std::size_t n, float* ring, std::size_t delay,
                  std::size_t& pos, float wet, float feedback);
