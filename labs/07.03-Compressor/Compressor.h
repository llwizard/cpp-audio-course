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

class Compressor
{
  public:
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    bool configure(double rate, double thresholdDb, double ratio, double attackMs,
                   double releaseMs)
    {
        return false;
    }
    void reset() {}
    double reductionDb() const { return {}; }
    void process(StereoView v) {}

  private:
    // Спроектируй состояние класса.
};
