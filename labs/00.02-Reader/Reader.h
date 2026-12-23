#pragma once
#include "../00.01-Cursor/Cursor.h"
#include <cstdint>
#include <algorithm>

class Reader
{
  public:
    bool bind(const std::int16_t* src, std::size_t n) { return false; }
    std::size_t remaining() const { return 0; }
    bool seek(std::size_t pos) { return false; }
    bool peek(std::int16_t& value) const { return false; }
    std::size_t read(std::int16_t* dst, std::size_t capacity) { return 0; }

  private:
    // TODO Совмести Cursor и адрес чужого массива.
};
