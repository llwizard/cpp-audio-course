#include "Looper.h"
#include "../../include/check.h"

int main()
{
    test("До подготовки",
         []() -> bool
         {
             Looper p;
             float l = 1, r = 3;
             REQUIRE(!p.start() && !p.play() && !p.prepare(0));
             p.tick(l, r);
             NEAR(l, 0);
             NEAR(r, 0);
             return true;
         });
    test("Автозапуск на границе",
         []() -> bool
         {
             Looper p;
             REQUIRE(p.prepare(2));
             RT(REQUIRE(p.start()); float l = 1, r = 2; p.tick(l, r); NEAR(r, 2); l = 3;
                r = 4; p.tick(l, r); REQUIRE(p.length() == 2); p.tick(l, r); NEAR(l, 1);
                NEAR(r, 2); p.tick(l, r); NEAR(l, 3););
             return true;
         });
    test("Короткий дубль и пауза",
         []() -> bool
         {
             Looper p;
             REQUIRE(p.prepare(12) && p.start());
             float l = 2, r = -1;
             p.tick(l, r);
             REQUIRE(p.play());
             p.stop();
             p.tick(l, r);
             NEAR(r, 0);
             REQUIRE(p.play());
             p.tick(l, r);
             NEAR(r, -1);
             NEAR(l, 2);
             return true;
         });
    test("Наложение сохраняется",
         []() -> bool
         {
             Looper p;
             REQUIRE(p.prepare(1) && p.start());
             float l = 1, r = -1;
             p.tick(l, r);
             p.overdub(true);
             l = 2;
             r = 3;
             p.tick(l, r);
             NEAR(l, 3);
             NEAR(r, 2);
             REQUIRE(p.play());
             p.tick(l, r);
             NEAR(l, 3);
             NEAR(r, 2);
             return true;
         });
    test("Смена записи и ёмкости",
         []() -> bool
         {
             Looper p;
             REQUIRE(p.prepare(3) && p.start());
             float a = 1, b = 1;
             p.tick(a, b);
             REQUIRE(!p.prepare(SIZE_MAX));
             REQUIRE(p.length() == 1);
             REQUIRE(p.start());
             REQUIRE(!p.length());
             p.tick(a, b);
             REQUIRE(p.prepare(4));
             REQUIRE(!p.play());
             return true;
         });
    return summary();
}
