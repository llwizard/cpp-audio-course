#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <numbers>
#include <vector>

// Вспомогательный вывод для опытов. Работает до реализации собственного WAV-кодека.
using Audio = std::vector<float>;
constexpr int fs = 48000;
constexpr double tau = 2 * std::numbers::pi;
static Audio output;
static bool stereo = false;

static void append(const Audio& x, bool pair = false, size_t gap = 7200)
{
    stereo = pair;
    output.insert(output.end(), x.begin(), x.end());
    output.resize(output.size() + gap * (pair ? 2 : 1));
}

// Входной сигнал для сравнения алгоритмов. Короткие плавные края.
[[maybe_unused]] static Audio probe(double hz = 330, size_t n = 33600)
{
    Audio x(n);
    for (size_t i = 0; i < n; ++i)
    {
        double w = std::min({size_t(240), i, n - 1 - i}) / 240.;
        x[i] = float(w * .7 * std::sin(tau * hz * i / fs));
    }
    return x;
}

static bool experiment();

int main(int argc, char** argv)
{
    if (argc != 2 || !experiment() || output.empty())
    {
        std::puts("Проверь свою реализацию и зависимости. Опыт не вернул данные.");
        return 1;
    }
    float peak = 0;
    for (float v : output)
    {
        if (!std::isfinite(v))
        {
            std::puts("В выходе есть NaN или Inf.");
            return 1;
        }
        peak = std::max(peak, std::abs(v));
    }
    if (peak == 0)
    {
        std::puts("На выходе только нули. Сначала реализуй функции и проверь тесты.");
        return 1;
    }
    const unsigned channels = stereo ? 2 : 1, bytes = 2 * output.size();
    std::ofstream wav(argv[1], std::ios::binary);
    auto put = [&](uint32_t x, unsigned n)
    {
        for (unsigned i = 0; i < n; i++)
            wav.put(static_cast<char>((x >> (8 * i)) & 255u));
    };
    wav.write("RIFF", 4);
    put(36 + bytes, 4);
    wav.write("WAVEfmt ", 8);
    put(16, 4);
    put(1, 2);
    put(channels, 2);
    put(fs, 4);
    put(fs * channels * 2, 4);
    put(2 * channels, 2);
    put(16, 2);
    wav.write("data", 4);
    put(bytes, 4);
    // Единый уровень прослушивания. Не выравниваем громкость разных фрагментов.
    for (float x : output)
        put(static_cast<uint16_t>(std::lround(std::clamp(x, -1.f, 1.f) * 6000)), 2);
    wav.close();
    if (!wav)
        return 1;
    std::printf("48 кГц · %u кан. · %.2f с · пик до вывода %.4g\n", channels,
                output.size() / double(fs * channels), peak);
    if (peak > 1)
        std::puts("В копии для прослушивания отсчёты за пределами ±1 обрезаны.");
    return 0;
}
