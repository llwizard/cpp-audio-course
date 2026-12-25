#pragma once
#include <cstddef>
struct Playback
{
    double position = 0;
    double step = 1;
    bool loop = false;
};
bool setSpeed(Playback& state, double step, bool loop);
void playBlock(Playback& state, const float* src, std::size_t length, float* dst,
               std::size_t n);
