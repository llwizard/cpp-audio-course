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

class Delay
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool prepare(size_t capacity) { return false; }
    void reset() {}
    void push(float x) {}
    float read(double distance) const { return {}; }
    float tick(float x, double distance, float feedback) { return {}; }

  private:
    // Спроектируй состояние класса.
};
