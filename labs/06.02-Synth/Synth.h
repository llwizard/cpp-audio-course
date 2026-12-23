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
#include "../05.01-Osc/Osc.h"
#include "../06.01-Envelope/Envelope.h"

class Synth
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool prepare(unsigned hz, size_t attack, size_t release) { return false; }
    bool noteOn(int note, float velocity) { return false; }
    void noteOff(int note) {}
    bool contains(int note) const { return false; }
    size_t voices() const { return {}; }
    void render(float* dst, size_t n) {}

  private:
    // Спроектируй состояние класса.
};
