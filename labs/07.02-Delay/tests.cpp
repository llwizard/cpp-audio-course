#include "Delay.h"
#include "../../include/check.h"

int main()
{
    test("Нулевая история",
         []() -> bool
         {
             Delay d;
             d.push(3);
             NEAR(d.read(1), 0);
             REQUIRE(!d.prepare(0) && d.prepare(2));
             NEAR(d.read(2), 0);
             return true;
         });
    test("Один слот",
         []() -> bool
         {
             Delay d;
             REQUIRE(d.prepare(1));
             NEAR(d.tick(1, 1, .5), 0);
             NEAR(d.tick(0, 1, .5), 1);
             NEAR(d.tick(0, 1, .5), .5);
             d.reset();
             NEAR(d.read(1), 0);
             return true;
         });
    test("Эхо с отрицательной связью",
         []() -> bool
         {
             Delay d;
             REQUIRE(d.prepare(3));
             float x[] = {1, 0, 0, 0, 0, 0, 0};
             RT(for (auto& a : x) a = d.tick(a, 2, -.5));
             SIGNAL(x, 0, 0, 1, 0, -.5, 0, .25);
             return true;
         });
    test("Дробный адрес через шов",
         []() -> bool
         {
             Delay d;
             REQUIRE(d.prepare(5));
             for (int i = 1; i <= 200; ++i)
             {
                 d.push(i);
                 if (i >= 5)
                 {
                     NEAR(d.read(1), i);
                     NEAR(d.read(2.25), i - 1.25);
                     NEAR(d.read(5), i - 4);
                 }
             }
             return true;
         });
    test("Отказ и очистка",
         []() -> bool
         {
             Delay d;
             REQUIRE(d.prepare(2));
             d.push(7);
             REQUIRE(!d.prepare(SIZE_MAX));
             NEAR(d.read(1), 7);
             NEAR(d.read(.9), 0);
             NEAR(d.read(NAN), 0);
             NEAR(d.read(2.1), 0);
             REQUIRE(d.prepare(2));
             NEAR(d.read(1), 0);
             return true;
         });
    return summary();
}
