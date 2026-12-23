#pragma once
#include <cstddef>

class Cursor
{
  public:
    explicit Cursor(std::size_t length = 0);
    std::size_t length() const;
    std::size_t position() const;
    std::size_t remaining() const;
    bool seek(std::size_t pos);
    std::size_t take(std::size_t requested);
    void reset(std::size_t length);

  private:
    // TODO Какие данные нужно хранить, а какие можно вычислять?
};
