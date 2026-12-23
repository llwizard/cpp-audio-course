#pragma once
#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <memory>
#include <utility>
#include <vector>

class Snapshot
{
  public:
    bool assign(const std::int16_t* src, std::size_t n) { return false; }
    bool crop(std::size_t start, std::size_t count) { return false; }
    const std::int16_t* data() const { return nullptr; }
    std::size_t size() const { return 0; }
    bool set(std::size_t pos, std::int16_t value) { return false; }
    void clear() {}

  private:
    // TODO Выбери владельца памяти и проверь поведение копий.
};
