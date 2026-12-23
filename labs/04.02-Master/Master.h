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
#include "../01.02-Meter/Meter.h"
#include "../04.01-Wave/Wave.h"

class Master
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool run(const Bytes& src, Bytes& dst, double targetDb, size_t fadeIn,
             size_t fadeOut) const
    {
        return false;
    }

  private:
    // Спроектируй состояние класса.
};
