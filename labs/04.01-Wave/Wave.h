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
#include "../01.01-Pcm16/Pcm16.h"
using Bytes = std::vector<uint8_t>;
struct Clip
{
    unsigned rate = 0, channels = 0;
    std::vector<float> samples;
};
class Wave
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool write(const Clip& in, Bytes& out) const { return false; }
    bool read(const Bytes& b, Clip& out) const { return false; }

  private:
    // Спроектируй состояние класса.
};
