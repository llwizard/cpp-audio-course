#pragma once
#include <cstddef>

struct Bin
{
    double re;
    double im;
};

bool fft(Bin* data, std::size_t n, bool inverse);
