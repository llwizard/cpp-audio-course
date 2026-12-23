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
#include "../01.03-Ramp/Ramp.h"
#include "../02.01-StereoView/StereoView.h"
#include "../07.02-Delay/Delay.h"

class PingPong
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool prepare(unsigned hz) { return false; }
    void reset() {}
    bool set(double ms, float feedback, float mix) { return false; }
    void process(StereoView v) {}

  private:
    // Спроектируй состояние класса.
};
