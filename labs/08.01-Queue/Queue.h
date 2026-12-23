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
struct Event
{
    uint64_t frame;
    float gain;
};
class Queue
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool push(Event e) { return false; }
    bool peek(Event& out) const { return false; }
    bool pop(Event& out) { return false; }

  private:
    // Спроектируй состояние класса.
};
