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
#include "../08.01-Queue/Queue.h"

class Automation
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    uint64_t position() const { return {}; }
    void reset() {}
    void process(StereoView v, Queue& q) {}

  private:
    // Спроектируй состояние класса.
};
