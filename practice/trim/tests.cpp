#include "Trim.h"
#include "../../include/check.h"

int main()
{
    test("Тихие края, отрицательная атака и внутренняя пауза", [] {
        float x[] = {0, .05f, -.7f, 0, .4f, .1f, 0, 9};
        size_t n = 7;
        RT(REQUIRE(trimSilence(x, n, .1f, 1)));
        REQUIRE(n == 5);
        SIGNAL(x, .05, -.7, 0, .4, .1, 0, 0, 9);
        return true;
    });
    test("Равенство порогу и один громкий сэмпл", [] {
        float x[] = {-.25f, .25f, -.5f, .25f};
        size_t n = 4;
        REQUIRE(trimSilence(x, n, .25f, 0));
        REQUIRE(n == 1);
        SIGNAL(x, -.5, 0, 0, 0);
        return true;
    });
    test("Нет сигнала выше порога, даже с запасом", [] {
        float x[] = {1, -1, .2f};
        size_t n = 3;
        REQUIRE(trimSilence(x, n, 1, SIZE_MAX));
        REQUIRE(n == 0);
        SIGNAL(x, 0, 0, 0);
        REQUIRE(trimSilence(nullptr, n, 0, 0));
        return true;
    });
    test("Разный доступный запас по краям", [] {
        float x[] = {0, 0, 0, 0, 1, .1f};
        size_t n = 6;
        REQUIRE(trimSilence(x, n, .2f, 2));
        REQUIRE(n == 4);
        SIGNAL(x, 0, 0, 1, .1, 0, 0);
        REQUIRE(trimSilence(x, n, .2f, SIZE_MAX));
        REQUIRE(n == 4);
        SIGNAL(x, 0, 0, 1, .1, 0, 0);
        return true;
    });
    test("Сдвиг с перекрытием и повторная обрезка", [] {
        float x[] = {0, 1, 2, 3, 4, 5, 6};
        size_t n = 7;
        for (int i = 0; i < 2; ++i)
        {
            RT(REQUIRE(trimSilence(x, n, 0, 0)));
            REQUIRE(n == 6);
            SIGNAL(x, 1, 2, 3, 4, 5, 6, 0);
        }
        return true;
    });
    test("Первый и последний сэмплы на границе", [] {
        float x[] = {1, 0, 0, 0, 0};
        size_t n = 5;
        REQUIRE(trimSilence(x, n, 0, 2));
        REQUIRE(n == 3);
        SIGNAL(x, 1, 0, 0, 0, 0);
        float y[] = {0, 0, -1};
        REQUIRE(trimSilence(y, n, 0, 0));
        REQUIRE(n == 1);
        SIGNAL(y, -1, 0, 0);
        return true;
    });
    test("Ошибка сохраняет n и данные", [] {
        float x[] = {0, .8f};
        size_t n = 2;
        for (float t : {-1.f, 1.1f, NAN, INFINITY})
        {
            REQUIRE(!trimSilence(x, n, t, 0));
            REQUIRE(n == 2);
            SIGNAL(x, 0, .8);
        }
        REQUIRE(!trimSilence(nullptr, n, 0, 0));
        REQUIRE(n == 2);
        n = 0;
        REQUIRE(!trimSilence(nullptr, n, NAN, 0));
        return true;
    });
    return summary();
}
