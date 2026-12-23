#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

class LowPass
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool set(double rate, double cutoff) { return false; }
    void reset(float value = 0) {}
    float tick(float x) { return {}; }
    void process(float* x, size_t n) {}

  private:
    // Спроектируй состояние класса.
};
