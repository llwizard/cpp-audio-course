#include "Beats.h"
#include "../../include/check.h"
#include <numbers>

int main()
{
    test("Сумма тонов и границы записи", [] {
        float x[] = {7, 9, 9, 9, 9, 9};
        double a = 0, b = .25;
        REQUIRE(mixTones(x + 1, 5, 4, 8, 2, 0, .5f, a, b));
        SIGNAL(x, 7, .5, 1, .5, 0, 9);
        NEAR(a, 0);
        NEAR(b, .25);
        return true;
    });
    test("Разные шаги и продолжение в следующем блоке", [] {
        float x[6] = {};
        double a = 0, b = 0;
        REQUIRE(mixTones(x, 6, 2, 8, 2, 1, .4f, a, b));
        NEAR(a, .5);
        NEAR(b, .25);
        REQUIRE(mixTones(x + 2, 4, 4, 8, 2, 1, .4f, a, b));
        SIGNAL(x, 0, .68284271, .4, -.11715729, 0, .11715729);
        NEAR(a, .5);
        NEAR(b, .75);
        return true;
    });
    test("Два тона в противофазе", [] {
        float x[23] = {};
        double a = -2.25, b = 5.25;
        REQUIRE(mixTones(x, 23, 23, 48000, 440, 440, .5f, a, b));
        for (auto v : x) NEAR(v, 0);
        NEAR(a, .75 + 23 * 440. / 48000);
        NEAR(b, .25 + 23 * 440. / 48000);
        return true;
    });
    test("При нулевой амплитуде обе фазы идут дальше", [] {
        float x[] = {2, 2};
        double a = -.25, b = 4;
        REQUIRE(mixTones(x, 2, 2, 8, 2, 1, 0, a, b));
        SIGNAL(x, 0, 0);
        NEAR(a, .25);
        NEAR(b, .25);
        return true;
    });
    test("Пустой блок оставляет исходные фазы", [] {
        double a = -.25, b = 7.5;
        REQUIRE(mixTones(nullptr, 0, 0, 8, 2, 1, .3f, a, b));
        NEAR(a, -.25);
        NEAR(b, 7.5);
        return true;
    });
    test("Нехватка места и неверные параметры не портят данные", [] {
        float x[] = {7, 8};
        double a = -.25, b = 5.25;
        REQUIRE(!mixTones(x, 1, 2, 8, 2, 1, .5f, a, b));
        REQUIRE(!mixTones(nullptr, 1, 1, 8, 2, 1, .5f, a, b));
        for (double rate : {0., -1., double(INFINITY), double(NAN)})
            REQUIRE(!mixTones(x, 2, 2, rate, 0, 0, .5f, a, b));
        for (double hz : {-1., 4., 9., double(NAN), double(INFINITY)}) {
            REQUIRE(!mixTones(x, 2, 2, 8, hz, 1, .5f, a, b));
            REQUIRE(!mixTones(x, 2, 2, 8, 1, hz, .5f, a, b));
        }
        for (float amp : {-1.f, .51f, NAN, INFINITY})
            REQUIRE(!mixTones(x, 2, 2, 8, 1, 2, amp, a, b));
        REQUIRE(!mixTones(nullptr, 0, 0, 8, 4, 2, .5f, a, b));
        double bad = NAN;
        REQUIRE(!mixTones(x, 2, 2, 8, 1, 2, .5f, bad, b));
        REQUIRE(std::isnan(bad));
        bad = INFINITY;
        REQUIRE(!mixTones(x, 2, 2, 8, 1, 2, .5f, a, bad));
        REQUIRE(bad == INFINITY);
        SIGNAL(x, 7, 8);
        NEAR(a, -.25);
        NEAR(b, 5.25);
        return true;
    });
    test("Секунда 440 + 444 Гц блоками по 127 сэмплов без new", [] {
        double a = 0, b = 0;
        float x[127] = {};
        for (std::size_t start = 0; start < 48000; start += 127) {
            auto n = std::min<std::size_t>(127, 48000 - start);
            RT(REQUIRE(mixTones(x, 127, n, 48000, 440, 444, .45f, a, b)));
            REQUIRE(a >= 0 && a < 1 && b >= 0 && b < 1);
            for (std::size_t j = 0; j < n; ++j) {
                double t = 2 * std::numbers::pi * (start + j) / 48000;
                NEAR(x[j], .45 * (std::sin(440*t) + std::sin(444*t)));
            }
        }
        return true;
    });
    return summary();
}
