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

class Ramp
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    void reset(float value) {}
    void target(float value, size_t n) {}
    float current() const { return {}; }
    float next() { return {}; }
    void process(float* x, size_t n) {}

  private:
    // Спроектируй состояние класса.
};
