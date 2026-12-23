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
#include "../02.02-Buffer/Buffer.h"

class Looper
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool prepare(size_t frames) { return false; }
    bool start() { return false; }
    bool play() { return false; }
    void stop() {}
    void overdub(bool on) {}
    size_t length() const { return {}; }
    void tick(float& l, float& r) {}

  private:
    // Спроектируй состояние класса.
};
