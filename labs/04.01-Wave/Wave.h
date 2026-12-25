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
namespace Wave
{
// TODO Реализуй функции по контракту.

inline bool write(const Clip& in, Bytes& out) { return false; }

inline bool read(const Bytes& b, Clip& out) { return false; }
} // namespace Wave
