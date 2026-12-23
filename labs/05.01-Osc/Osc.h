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

class Osc
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool tune(double rate, double hz) { return false; }
    void reset(double phase) {}
    double midi(int note) const { return {}; }
    float next(bool saw = false) { return {}; }
    void render(float* dst, size_t n, bool saw = false) {}

  private:
    // Спроектируй состояние класса.
};
