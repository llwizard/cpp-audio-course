#pragma once
#include "../00.01-Cursor/Cursor.h"
#include "../00.03-Snapshot/Snapshot.h"
#include "../00.04-AudioFormat/AudioFormat.h"
#include <algorithm>

class Player
{
  public:
    bool load(const std::int16_t* src, std::size_t samples, const AudioFormat& format)
    {
        return false;
    }
    std::size_t frames() const { return 0; }
    std::size_t position() const { return 0; }
    double duration() const { return 0; }
    bool seek(std::size_t frame) { return false; }
    void loop(bool enabled) {}
    std::size_t render(std::int16_t* dst, std::size_t capacity) { return 0; }

  private:
    // TODO Объедини готовые классы. Не храни адрес временного аргумента.
};
