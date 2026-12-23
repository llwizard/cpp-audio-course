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

class Buffer
{
  public:
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;
    // TODO Реализуй контракт. Можно добавить свои методы и типы.
    Buffer() {}
    Buffer(Buffer&& other) noexcept {}
    Buffer& operator=(Buffer&& other) noexcept { return *this; }
    size_t size() const { return {}; }
    StereoView view() { return {}; }
    void clear() {}
    bool resize(size_t n) { return false; }

  private:
    // Спроектируй состояние класса.
};
