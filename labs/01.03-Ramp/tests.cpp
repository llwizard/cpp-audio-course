#include "Ramp.h"
#include "../../include/check.h"

int main()
{
    test("Точная граница перехода",
         []() -> bool
         {
             Ramp r;
             NEAR(r.current(), 1);
             r.target(0, 4);
             NEAR(r.current(), 1);
             float x[] = {1, 1, 1, 1, 1};
             RT(r.process(x, 5));
             SIGNAL(x, .75, .5, .25, 0, 0);
             return true;
         });
    test("Два блока с паузой",
         []() -> bool
         {
             Ramp r;
             r.reset(0);
             r.target(2, 4);
             float x[] = {2, 2, 2, 2};
             r.process(x, 1);
             r.process(nullptr, 0);
             r.process(x + 1, 3);
             SIGNAL(x, 1, 2, 3, 4);
             return true;
         });
    test("Разворот",
         []() -> bool
         {
             Ramp r;
             r.target(0, 10);
             NEAR(r.next(), .9);
             r.target(-.1f, 2);
             NEAR(r.next(), .4);
             NEAR(r.next(), -.1);
             return true;
         });
    test("Мгновенный переход и reset",
         []() -> bool
         {
             Ramp r;
             r.target(3, 10);
             r.target(-2, 0);
             NEAR(r.current(), -2);
             r.target(8, 1);
             NEAR(r.next(), 8);
             r.target(0, 7);
             r.reset(4);
             NEAR(r.next(), 4);
             return true;
         });
    test("Длинная автоматизация",
         []() -> bool
         {
             Ramp r, b;
             r.target(.1234f, 100003);
             for (int i = 0; i < 100003; i++)
                 r.next();
             REQUIRE(r.current() == .1234f);
             NEAR(b.next(), 1);
             return true;
         });
    return summary();
}
