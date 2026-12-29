#include "Average.h"
#include "../../include/check.h"

int main()
{
    test("Первые окна и исключение старого значения", [] {
        float x[] = {2, 4, 6, 8, -2}, y[6] = {0, 0, 0, 0, 0, 7};
        RT(REQUIRE(movingAverage(x, 5, 3, y)));
        SIGNAL(y, 2, 3, 4, 6, 4, 7);
        SIGNAL(x, 2, 4, 6, 8, -2);
        return true;
    });
    test("Единичное и очень длинное окно", [] {
        float x[] = {-1, 0, 1, 1}, y[4] = {};
        REQUIRE(movingAverage(x, 4, 1, y));
        SIGNAL(y, -1, 0, 1, 1);
        REQUIRE(movingAverage(x, 4, SIZE_MAX, y));
        SIGNAL(y, -1, -.5, 0, .25);
        return true;
    });
    test("Положительная и отрицательная полуволны", [] {
        float x[] = {0, 1, 0, -1, 0, 1, 0, -1}, y[8] = {};
        REQUIRE(movingAverage(x, 8, 4, y));
        SIGNAL(y, 0, .5, 1./3, 0, 0, 0, 0, 0);
        return true;
    });
    test("Точность накопления", [] {
        float x[] = {1e8f, 1, -1e8f, 2}, y[4] = {};
        REQUIRE(movingAverage(x, 4, 3, y));
        NEAR(y[2], 1./3);
        return true;
    });
    test("Нулевое окно и пустой вход", [] {
        float x = 1, y = 9;
        REQUIRE(!movingAverage(&x, 1, 0, &y));
        REQUIRE(!movingAverage(nullptr, 1, 1, &y));
        REQUIRE(!movingAverage(&x, 1, 1, nullptr));
        REQUIRE(!movingAverage(nullptr, 0, 0, nullptr));
        REQUIRE(movingAverage(nullptr, 0, 4, nullptr));
        REQUIRE(y == 9);
        return true;
    });
    test("Сравнение с прямым пересчётом каждого окна", [] {
        float x[97], y[97] = {};
        for (int i = 0; i < 97; ++i) x[i] = std::sin(i * .15);
        for (int w = 1; w <= 100; ++w)
        {
            RT(REQUIRE(movingAverage(x, 97, w, y)));
            for (int i = 0; i < 97; ++i)
            {
                double sum = 0;
                for (int j = std::max(0, i - w + 1); j <= i; ++j) sum += x[j];
                NEAR(y[i], sum / std::min(w, i + 1));
            }
        }
        return true;
    });
    return summary();
}
