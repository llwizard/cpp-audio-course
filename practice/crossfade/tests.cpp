#include "Crossfade.h"
#include "../../include/check.h"

int main()
{
    test("Склейка без перекрытия и незанятый хвост", [] {
        float a[] = {.1f, 1}, b[] = {-1, 0, .4f}, y[] = {0, 0, 0, 0, 0, 8};
        size_t n = 99;
        RT(REQUIRE(crossfade(a, 2, b, 3, 0, y, 6, n)));
        REQUIRE(n == 5);
        SIGNAL(y, .1, 1, -1, 0, .4, 8);
        return true;
    });
    test("Разные длины и смещение обоих входов", [] {
        float a[] = {.1f, .2f, 1, .8f, -.3f}, b[] = {.7f, -.2f, -.5f, .9f};
        float y[6] = {};
        size_t n = 0;
        RT(REQUIRE(crossfade(a, 5, b, 4, 3, y, 6, n)));
        REQUIRE(n == 6);
        SIGNAL(y, .1, .2, 1, .3, -.5, .9);
        SIGNAL(a, .1, .2, 1, .8, -.3);
        SIGNAL(b, .7, -.2, -.5, .9);
        return true;
    });
    test("Один общий сэмпл и перекрытие из двух", [] {
        float a[] = {1, .5f}, b[] = {-.25f, -.8f}, y[3] = {};
        size_t n = 0;
        REQUIRE(crossfade(a, 2, b, 2, 1, y, 3, n));
        REQUIRE(n == 3);
        SIGNAL(y, 1, .125, -.8);
        REQUIRE(crossfade(a, 2, b, 2, 2, y, 3, n));
        REQUIRE(n == 2);
        SIGNAL(y, 1, -.8, -.8);
        return true;
    });
    test("Ограничение более коротким входом с обеих сторон", [] {
        float a[] = {1, 1, 1, 1}, b[] = {-1, -1, -1}, y[4] = {};
        size_t n = 0;
        REQUIRE(crossfade(a, 4, b, 3, SIZE_MAX, y, 4, n));
        REQUIRE(n == 4);
        SIGNAL(y, 1, 1, 0, -1);
        REQUIRE(crossfade(b, 3, a, 4, SIZE_MAX, y, 4, n));
        REQUIRE(n == 4);
        SIGNAL(y, -1, 0, 1, 1);
        return true;
    });
    test("Линейный переход и сохранение уровня", [] {
        float a[] = {.6f, .6f, .6f, .6f, .6f}, b[] = {0, 0, 0, 0, 0}, y[5] = {};
        size_t n = 0;
        REQUIRE(crossfade(a, 5, b, 5, 5, y, 5, n));
        REQUIRE(n == 5);
        SIGNAL(y, .6, .45, .3, .15, 0);
        std::fill_n(b, 5, .6f);
        REQUIRE(crossfade(a, 5, b, 5, 5, y, 5, n));
        SIGNAL(y, .6, .6, .6, .6, .6);
        return true;
    });
    test("Один или оба входа пусты", [] {
        float x[] = {1, -1}, y[2] = {};
        size_t n = 8;
        REQUIRE(crossfade(nullptr, 0, nullptr, 0, 2, nullptr, 0, n));
        REQUIRE(n == 0);
        REQUIRE(crossfade(nullptr, 0, x, 2, 2, y, 2, n));
        REQUIRE(n == 2);
        SIGNAL(y, 1, -1);
        y[0] = 0;
        REQUIRE(crossfade(x, 2, nullptr, 0, 2, y, 2, n));
        REQUIRE(n == 2);
        SIGNAL(y, 1, -1);
        return true;
    });
    test("Ошибки не меняют результат и written", [] {
        float a[] = {1, 0}, b[] = {0, 1}, y[] = {7, 8, 9};
        size_t n = 44;
        REQUIRE(!crossfade(a, 2, b, 2, 1, y, 2, n));
        REQUIRE(!crossfade(a, SIZE_MAX, b, 2, 1, y, 3, n));
        REQUIRE(!crossfade(nullptr, 2, b, 2, 1, y, 3, n));
        REQUIRE(!crossfade(a, 2, nullptr, 2, 1, y, 3, n));
        REQUIRE(!crossfade(a, 2, b, 2, 1, nullptr, 3, n));
        REQUIRE(n == 44);
        SIGNAL(y, 7, 8, 9);
        return true;
    });
    return summary();
}
