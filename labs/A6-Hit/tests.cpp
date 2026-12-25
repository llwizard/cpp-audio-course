#include "Hit.h"
#include "../../include/check.h"
#include <numbers>

int main()
{
    test("Сухой удар и длина стереоблока",
         []()
         {
             Hit h;
             h.pan = -1;
             float x[18] = {};
             x[16] = 7;
             REQUIRE(renderHit(x, 8, 48000, h, nullptr, 0));
             NEAR(x[0], 0);
             NEAR(x[14], 0);
             NEAR(x[16], 7);
             for (int i = 1; i < 16; i += 2)
                 NEAR(x[i], 0);
             NEAR(peakOf(x, 16), .8);
             return true;
         });
    test("Спад частоты и огибающая",
         []()
         {
             Hit h{1200, 100, 1, 0, 1};
             float x[128] = {};
             REQUIRE(renderHit(x, 64, 8000, h, nullptr, 0));
             double body[64], peak = 0;
             for (int i = 0; i < 64; i++)
             {
                 double t = i / 63.;
                 double cycles = (i * 1200. - 1100. * i * (i - 1) / 126.) / 8000;
                 body[i] = std::sin(2 * std::numbers::pi * cycles) * (1 - t) * (1 - t);
                 peak = std::max(peak, std::abs(body[i]));
             }
             for (int i = 0; i < 64; i++)
             {
                 NEAR(x[2 * i], 0);
                 NEAR(x[2 * i + 1], .8 * body[i] / peak);
             }
             return true;
         });
    test("Слой атаки играет с двойной скоростью",
         []()
         {
             Hit h{2000, 2000, 2, 1, -1};
             float x[10] = {}, a[] = {0, 9, -.5625f, 4, 1};
             REQUIRE(renderHit(x, 5, 8000, h, a, 5));
             SIGNAL(x, 0, 0, 0, 0, .8, 0, -.05, 0, 0, 0);
             return true;
         });
    test("Два независимых запуска",
         []()
         {
             Hit h;
             float x[256] = {}, y[256] = {}, a[] = {1, -1, .3f};
             REQUIRE(renderHit(x, 128, 44100, h, a, 3) && renderHit(y, 128, 44100, h, a, 3));
             REQUIRE(std::equal(x, x + 256, y));
             NEAR(peakOf(x, 256), .8 / std::sqrt(2.));
             NEAR(a[1], -1);
             return true;
         });
    test("Отказ до записи",
         []()
         {
             Hit h;
             float x[16];
             std::fill_n(x, 16, 7);
             REQUIRE(!renderHit(x, 8, 8000, h, nullptr, 3) &&
                     !renderHit(nullptr, 8, 44100, h, nullptr, 0));
             REQUIRE(!renderHit(x, 3, 48000, h, nullptr, 0) &&
                     !renderHit(x, SIZE_MAX, 48000, h, nullptr, 0) &&
                     !renderHit(x, 8, 7999, h, nullptr, 0));
             for (float v : x)
                 NEAR(v, 7);
             return true;
         });
    test("Некорректные параметры",
         []()
         {
             float x[16];
             std::fill_n(x, 16, 7);
             for (Hit h : {Hit{4000, 42}, Hit{40, 50}, Hit{50, 0}, Hit{100, 30, 0},
                           Hit{100, 30, 1, NAN}, Hit{100, 30, 1, .5f, -2}})
                 REQUIRE(!renderHit(x, 8, 8000, h, nullptr, 0));
             for (float v : x)
                 NEAR(v, 7);
             return true;
         });
    return summary();
}
