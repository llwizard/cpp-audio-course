#include "Overlay.h"
#include "../../include/check.h"

int main()
{
    test("Сложение со сдвигом и общий пик", []() {
        float a[] = {.5f, -.75f, .5f, 1, 7};
        float b[] = {-.75f, -.5f};
        RT(REQUIRE(overlay(a, 4, b, 2, 1, 0, 0, .75f)));
        SIGNAL(a, .25, -.75, 0, .5, 7);
        SIGNAL(b, -.75, -.5);
        return true;
    });
    test("Переходы действуют только на добавленный звук", []() {
        float a[] = {1, 1, 1, 1, 1};
        float b[] = {1, 1, 1};
        REQUIRE(overlay(a, 5, b, 3, 1, 2, 2, .8f));
        SIGNAL(a, .4, .4, .8, .4, .4);
        SIGNAL(b, 1, 1, 1);
        return true;
    });
    test("Пересечение двух переходов", []() {
        float a[] = {1, 0, 0, 0, 0, 0};
        const float b[] = {1, 1, 1, 1, 1};
        RT(REQUIRE(overlay(a, 6, b, 5, 1, 5, 5, 1)));
        SIGNAL(a, 1, 0, .1875, .25, .1875, 0);
        return true;
    });
    test("Затухание заканчивается на последнем доступном сэмпле", []() {
        float a[] = {1, 0, 0, 0, 9};
        const float b[] = {1, -1, 1, -1, 1};
        REQUIRE(overlay(a, 4, b, 5, 1, 0, SIZE_MAX, 1));
        SIGNAL(a, 1, 1, -.5, 0, 9);
        return true;
    });
    test("Один сэмпл и переходы длиной один", []() {
        float a[] = {1, 0, 0, 0};
        const float b[] = {1, -1, 1};
        REQUIRE(overlay(a, 4, b, 3, 1, 1, 1, 1));
        SIGNAL(a, 1, 0, -1, 0);
        REQUIRE(overlay(a, 4, b, 3, 3, SIZE_MAX, 0, 1));
        SIGNAL(a, 1, 0, -1, 0);
        REQUIRE(overlay(a, 4, b, 1, 3, 0, 0, 1));
        SIGNAL(a, 1, 0, -1, 1);
        return true;
    });
    test("Противофаза, усиление и нулевой целевой пик", []() {
        float a[] = {.25f, -.25f};
        const float b[] = {-.25f, .25f};
        REQUIRE(overlay(a, 2, b, 2, 0, 0, 0, .5f));
        SIGNAL(a, 0, 0);
        REQUIRE(overlay(a, 2, b, 2, 0, 0, 0, .5f));
        SIGNAL(a, -.5, .5);
        REQUIRE(overlay(a, 2, b, 2, 0, 0, 0, 0));
        SIGNAL(a, 0, 0);
        return true;
    });
    test("Пустое наложение сохраняет уровень", []() {
        float a[] = {1, -1};
        const float b[] = {.25f};
        REQUIRE(overlay(nullptr, 0, nullptr, 0, 0, 0, 0, 1));
        REQUIRE(overlay(a, 2, nullptr, 0, 0, 2, 2, .5f));
        REQUIRE(overlay(a, 2, b, 1, 2, 0, 0, .5f));
        SIGNAL(a, 1, -1);
        return true;
    });
    test("Отказ до изменения массивов", []() {
        float a[] = {.5f, 1}, b[] = {.25f};
        for (float t : {-1.f, 1.1f, INFINITY, NAN}) {
            REQUIRE(!overlay(a, 2, b, 1, 0, 0, 0, t));
            SIGNAL(a, .5, 1);
        }
        REQUIRE(!overlay(a, 2, b, 1, SIZE_MAX, 0, 0, 1));
        REQUIRE(!overlay(a, 2, nullptr, 1, 0, 0, 0, 1));
        REQUIRE(!overlay(nullptr, 2, b, 1, 0, 0, 0, 1));
        REQUIRE(!overlay(a, 2, b, 1, 2, 0, 0, NAN));
        SIGNAL(a, .5, 1);
        SIGNAL(b, .25);
        return true;
    });
    return summary();
}
