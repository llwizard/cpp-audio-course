#include "Reverse.h"
#include "../../include/check.h"

int main()
{
    test("Только выделенные четыре сэмпла", [] {
        float x[] = {9, 8, 1, 2, 3, 4, 7};
        RT(REQUIRE(reverseRange(x, 7, 2, 4)));
        SIGNAL(x, 9, 8, 4, 3, 2, 1, 7);
        return true;
    });
    test("Нечётная длина и отрицательные значения", [] {
        float x[] = {1, -.4f, .5f, 0, -1};
        REQUIRE(reverseRange(x, 5, 0, 5));
        SIGNAL(x, -1, 0, .5, -.4, 1);
        return true;
    });
    test("Выделение до конца без переполнения", [] {
        float x[] = {8, 0, 1, 2, 3, 9};
        REQUIRE(reverseRange(x + 1, 4, 1, SIZE_MAX));
        SIGNAL(x, 8, 0, 3, 2, 1, 9);
        return true;
    });
    test("Ноль и один сэмпл", [] {
        float x[] = {4, 1, 2};
        REQUIRE(reverseRange(nullptr, 0, 0, 42));
        REQUIRE(reverseRange(x, 3, 3, SIZE_MAX));
        REQUIRE(reverseRange(x, 3, 1, 0));
        REQUIRE(reverseRange(x, 3, 2, 1));
        SIGNAL(x, 4, 1, 2);
        return true;
    });
    test("Некорректный диапазон без записи", [] {
        float x[] = {6, 4};
        REQUIRE(!reverseRange(x, 2, 3, 0));
        REQUIRE(!reverseRange(x, 2, SIZE_MAX, 5));
        REQUIRE(!reverseRange(nullptr, 2, 0, 0));
        SIGNAL(x, 6, 4);
        return true;
    });
    test("Все выделения в 17 сэмплах и повторный разворот", [] {
        for (size_t s = 0; s <= 17; ++s)
            for (size_t len = 0; len <= 18; ++len)
            {
                float x[17];
                for (int i = 0; i < 17; ++i)
                    x[i] = float(i);
                RT(REQUIRE(reverseRange(x, 17, s, len)));
                size_t end = std::min(s + len, size_t(17));
                for (size_t i = 0; i < 17; ++i)
                    NEAR(x[i], i >= s && i < end ? s + end - i - 1 : i);
                REQUIRE(reverseRange(x, 17, s, len));
                for (size_t i = 0; i < 17; ++i)
                    NEAR(x[i], i);
            }
        return true;
    });
    return summary();
}
