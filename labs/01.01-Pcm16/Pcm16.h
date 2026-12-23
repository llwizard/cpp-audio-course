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

class Pcm16
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool decode(const int16_t* src, size_t n, float* dst, size_t capacity) const
    {
        return false;
    }
    bool encode(const float* src, size_t n, int16_t* dst, size_t capacity) const
    {
        return false;
    }

  private:
    // Спроектируй состояние класса.
};
