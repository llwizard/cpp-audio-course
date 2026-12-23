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
#include "../02.01-StereoView/StereoView.h"

class Mixer
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool config(size_t slot, float gain, float pan, bool mute) { return false; }
    bool send(size_t slot, const float* mono, size_t n) { return false; }
    size_t pending() const { return {}; }
    void mix(StereoView out) {}

  private:
    // Спроектируй состояние класса.
};
