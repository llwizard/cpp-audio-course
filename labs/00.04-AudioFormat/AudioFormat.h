#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>

class AudioFormat
{
  public:
    bool configure(unsigned rateHz, unsigned channels) { return false; }
    unsigned rate() const { return 0; }
    unsigned channels() const { return 0; }
    bool framesFor(std::size_t samples, std::size_t& frames) const { return false; }
    bool bytesFor(std::size_t frames, std::size_t& bytes) const { return false; }
    double seconds(std::size_t frames) const { return 0; }
    double nyquistHz() const { return 0; }

  private:
    // TODO Храни только проверенный формат.
};
