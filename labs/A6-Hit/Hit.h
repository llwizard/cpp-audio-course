#pragma once
#include <cstddef>
#include "../A2-Sine/Sine.h"
#include "../A3-Level/Level.h"
#include "../A4-Stereo/Stereo.h"
#include "../A5-Playback/Playback.h"
#include <vector>
struct Hit
{
    double startHz = 160;
    double endHz = 48;
    double speed = 1;
    float amount = 0.25f;
    double pan = 0;
};
bool renderHit(float* dst, std::size_t frames, unsigned rate, const Hit& h,
               const float* click, std::size_t clickSize);
