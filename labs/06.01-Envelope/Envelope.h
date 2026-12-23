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

class Envelope
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    void configure(size_t attack, size_t decayTime, float sustain, size_t release) {}
    void on() {}
    void off() {}
    bool active() const { return false; }
    float next() { return {}; }
    void process(float* x, size_t nSamples) {}

  private:
    // Спроектируй состояние класса.
};
