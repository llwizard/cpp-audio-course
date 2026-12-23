#include "Osc.h"
#include "../../include/check.h"

int main()
{
    test("Строй",
         []() -> bool
         {
             Osc o;
             NEAR(o.midi(69), 440);
             NEAR(o.midi(60), 261.625565);
             NEAR(o.midi(0), 8.175799);
             NEAR(o.midi(127), 12543.853951);
             NEAR(o.midi(-1) + o.midi(128), 0);
             return true;
         });
    test("Четыре точки",
         []() -> bool
         {
             Osc o;
             REQUIRE(o.tune(8, 2));
             float x[5] = {};
             RT(o.render(x, 2); o.render(nullptr, 0); o.render(x + 2, 3));
             SIGNAL(x, 0, 1, 0, -1, 0);
             return true;
         });
    test("Пила и отрицательная фаза",
         []() -> bool
         {
             Osc o;
             REQUIRE(o.tune(4, 1));
             o.reset(-.25);
             float x[5] = {};
             o.render(x, 5, true);
             SIGNAL(x, .5, -1, -.5, 0, .5);
             return true;
         });
    test("Граница Найквиста",
         []() -> bool
         {
             Osc o;
             REQUIRE(o.tune(8, 2));
             REQUIRE(!o.tune(8, 4) && !o.tune(0, 0) && !o.tune(INFINITY, 0) &&
                     !o.tune(10, -1) && !o.tune(10, NAN));
             NEAR(o.next(), 0);
             NEAR(o.next(), 1);
             return true;
         });
    test("Перестройка без скачка",
         []() -> bool
         {
             Osc o;
             REQUIRE(o.tune(8, 2));
             o.next();
             REQUIRE(o.tune(48000, 0));
             NEAR(o.next(), 1);
             NEAR(o.next(), 1);
             return true;
         });
    test("Спектр за секунду",
         []() -> bool
         {
             Osc o;
             double s = 0, c = 0;
             for (int i = 0; i < 48000; ++i)
             {
                 double x = o.next(), a = i * 440 * 6.283185307179586 / 48000;
                 s += x * std::sin(a);
                 c += x * std::cos(a);
             }
             NEAR(s / 24000, 1);
             NEAR(c / 24000, 0);
             return true;
         });
    return summary();
}
