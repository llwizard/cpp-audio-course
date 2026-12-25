#include "Stereo.h"
#include "../../include/check.h"
#include <numbers>

int main()
{
    test("Лево и право",
         []()
         {
             float x[] = {1, -2}, d[5] = {0, 0, 0, 0, 8};
             REQUIRE(panMono(x, 2, d, 5, -1));
             SIGNAL(d, 1, 0, -2, 0, 8);
             REQUIRE(panMono(x, 2, d, 5, 1));
             SIGNAL(d, 0, 1, 0, -2, 8);
             return true;
         });
    test("Центр и постоянная мощность",
         []()
         {
             float x = 1, d[2] = {};
             for (int i = -10; i <= 10; i++)
             {
                 RT(REQUIRE(panMono(&x, 1, d, 2, i * .1)));
                 NEAR(d[0], std::cos((1 + i * .1) * std::numbers::pi / 4));
                 NEAR(d[0] * d[0] + d[1] * d[1], 1);
             }
             return true;
         });
    test("Полярность и сведение",
         []()
         {
             float a[] = {1, -1, .2f, .6f, -.5f, -.5f}, d[] = {9, 9, 9, 7};
             RT(REQUIRE(foldMono(a, 3, d, 4)));
             SIGNAL(d, 0, .4, -.5, 7);
             return true;
         });
    test("Проверки до записи",
         []()
         {
             float a[] = {1, 2, 3, 4}, d[] = {9, 8};
             REQUIRE(!panMono(a, 2, d, 2, 0) && !foldMono(a, 2, d, 1));
             REQUIRE(!panMono(a, 1, d, 2, NAN) && !panMono(a, 1, d, 2, 1.1));
             SIGNAL(d, 9, 8);
             return true;
         });
    test("Переполнение размера",
         []()
         {
             float a = 1, d = 8;
             REQUIRE(!panMono(&a, SIZE_MAX, &d, SIZE_MAX, 0));
             REQUIRE(!foldMono(&a, SIZE_MAX, &d, SIZE_MAX));
             NEAR(d, 8);
             return true;
         });
    test("Пустые массивы",
         []()
         {
             float d = 9;
             REQUIRE(panMono(nullptr, 0, nullptr, 0, 0) && foldMono(nullptr, 0, nullptr, 0));
             REQUIRE(!panMono(nullptr, 1, &d, 2, 0) && !foldMono(&d, 1, nullptr, 1));
             NEAR(d, 9);
             return true;
         });
    return summary();
}
