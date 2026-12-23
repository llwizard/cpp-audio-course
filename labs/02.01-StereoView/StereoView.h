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

class StereoView
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    void planar(float* l, float* r, size_t n) {}
    void packed(float* lr, size_t n) {}
    size_t size() const { return {}; }
    float* at(size_t channel, size_t frame) const { return {}; }
    StereoView slice(size_t start, size_t n) const { return {}; }
    void matrix(float a, float b, float c, float d) {}

  private:
    // Спроектируй состояние класса.
};
