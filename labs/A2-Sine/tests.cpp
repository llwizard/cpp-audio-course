#include "Sine.h"
#include "../../include/check.h"
#include <numbers>

int main()
{
    test("Доли оборота",
         []()
         {
             NEAR(sineAt(0), 0);
             NEAR(sineAt(.25), 1);
             NEAR(sineAt(.5), 0);
             NEAR(sineAt(-.25), -1);
             NEAR(sineAt(2.125), std::sqrt(.5));
             return true;
         });
    test("Сначала значение, потом шаг",
         []()
         {
             double p = 0;
             float x[5] = {};
             REQUIRE(writeSine(x, 5, 8, 2, .5, p));
             SIGNAL(x, 0, .5, 0, -.5, 0);
             NEAR(p, .25);
             return true;
         });
    test("Пауза и нулевая частота",
         []()
         {
             double p = -.25;
             float x[2] = {};
             REQUIRE(writeSine(nullptr, 0, 48, 1, 1, p));
             NEAR(p, -.25);
             REQUIRE(writeSine(x, 2, 48, 0, 1, p));
             SIGNAL(x, -1, -1);
             NEAR(p, .75);
             return true;
         });
    test("Отказ не портит блок",
         []()
         {
             double p = .3;
             float x = 9;
             for (double f : {-1., 24000., double(NAN)})
                 REQUIRE(!writeSine(&x, 1, 48000, f, 1, p));
             REQUIRE(!writeSine(&x, 1, INFINITY, 2, 1, p) &&
                     !writeSine(&x, 1, 48000, 2, 1.1, p) &&
                     !writeSine(nullptr, 1, 48000, 2, 1, p));
             NEAR(x, 9);
             NEAR(p, .3);
             return true;
         });
    test("Ля с дробным периодом",
         []()
         {
             double p = .125;
             float x[137];
             for (int b = 0; b < 350; b++)
             {
                 RT(REQUIRE(writeSine(x, 137, 48000, 440, .8f, p)));
                 for (int j = 0; j < 137; j++)
                     NEAR(x[j], .8 * std::sin(2 * std::numbers::pi *
                                              (.125 + (137 * b + j) * 440. / 48000)));
                 REQUIRE(p >= 0 && p < 1);
             }
             return true;
         });
    test("Нулевая амплитуда сохраняет ход времени",
         []()
         {
             double p = 0;
             float x[] = {8, 9, 10};
             REQUIRE(writeSine(x, 2, 8, 2, 0, p));
             SIGNAL(x, 0, 0, 10);
             NEAR(p, .5);
             return true;
         });
    return summary();
}
