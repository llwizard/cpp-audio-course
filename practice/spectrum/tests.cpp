#include "Spectrum.h"
#include "../../include/check.h"
#include <numbers>

constexpr double tau = 2 * std::numbers::pi;

int main()
{
    test("Одна точка и пара", [] {
        Bin x[] = {{1, -3}, {2, 4}, {8, 7}};
        REQUIRE(fft(x, 1, false));
        NEAR(x[0].re, 1);
        NEAR(x[0].im, -3);
        REQUIRE(fft(x, 2, false));
        NEAR(x[0].re, 3);
        NEAR(x[0].im, 1);
        NEAR(x[1].re, -1);
        NEAR(x[1].im, -7);
        NEAR(x[2].re, 8);
        NEAR(x[2].im, 7);
        return true;
    });
    test("Один период, знак и зеркальная пара", [] {
        Bin x[] = {{0, 0}, {1, 0}, {0, 0}, {-1, 0}};
        RT(REQUIRE(fft(x, 4, false)));
        for (auto v : x) NEAR(v.re, 0);
        NEAR(x[0].im, 0);
        NEAR(x[1].im, -2);
        NEAR(x[2].im, 0);
        NEAR(x[3].im, 2);
        return true;
    });
    test("Независимая проверка обоих направлений через DFT", [] {
        for (bool inverse : {false, true})
            for (size_t n = 2; n <= 64; n *= 2)
            {
                Bin x[64], y[64];
                for (size_t i = 0; i < n; ++i)
                    x[i] = y[i] = {std::cos(.7*i), std::sin(.43*i) - .2};
                RT(REQUIRE(fft(y, n, inverse)));
                for (size_t k = 0; k < n; ++k)
                {
                    double a = 0, b = 0;
                    for (size_t i = 0; i < n; ++i)
                    {
                        double t = (inverse ? tau : -tau) * i * k / n;
                        a += x[i].re * std::cos(t) - x[i].im * std::sin(t);
                        b += x[i].re * std::sin(t) + x[i].im * std::cos(t);
                    }
                    NEAR(y[k].re, a / (inverse ? n : 1));
                    NEAR(y[k].im, b / (inverse ? n : 1));
                }
            }
        return true;
    });
    test("Постоянный уровень и частота Найквиста", [] {
        Bin x[16] = {};
        for (size_t i = 0; i < 16; ++i) x[i].re = .25 + (i % 2 ? -.5 : .5);
        REQUIRE(fft(x, 16, false));
        for (size_t i = 0; i < 16; ++i)
        {
            NEAR(x[i].re, i == 0 ? 4 : i == 8 ? 8 : 0);
            NEAR(x[i].im, 0);
        }
        return true;
    });
    test("Недопустимый размер и пустой указатель", [] {
        Bin x[] = {{1, 2}, {3, 4}, {5, 6}};
        for (size_t n : {0, 3, 131072})
        {
            REQUIRE(!fft(x, n, true));
            for (size_t i = 0; i < 3; ++i)
            {
                NEAR(x[i].re, 2*i+1);
                NEAR(x[i].im, 2*i+2);
            }
        }
        REQUIRE(!fft(nullptr, 8, false));
        return true;
    });
    test("65 536 точек туда и обратно", [] {
        constexpr size_t n = 65536;
        std::vector<Bin> x(n);
        for (size_t i = 0; i < n; ++i) x[i] = {std::sin(.33*i), std::cos(.11*i)};
        RT(REQUIRE(fft(x.data(), n, false)));
        RT(REQUIRE(fft(x.data(), n, true)));
        for (size_t i = 0; i < n; ++i)
        {
            NEAR(x[i].re, std::sin(.33*i));
            NEAR(x[i].im, std::cos(.11*i));
        }
        return true;
    });
    return summary();
}
