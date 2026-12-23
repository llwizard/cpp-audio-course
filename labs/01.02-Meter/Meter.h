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

class Meter
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    void reset() {}
    void push(const float* x, size_t n) {}
    size_t count() const { return {}; }
    size_t clipped() const { return {}; }
    double peak() const { return {}; }
    double rms() const { return {}; }
    double rmsDb() const { return {}; }

  private:
    // Спроектируй состояние класса.
};
