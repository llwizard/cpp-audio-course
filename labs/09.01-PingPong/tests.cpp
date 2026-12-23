#include "PingPong.h"
#include "../../include/check.h"

int main()
{
    test("Первое и встречное эхо",
         []() -> bool
         {
             PingPong p;
             REQUIRE(p.prepare(8000) && p.set(1, .5, .5));
             float l[25] = {1}, r[25] = {};
             StereoView v;
             v.planar(l, r, 25);
             RT(p.process(v));
             for (int i = 0; i < 25; i++)
             {
                 NEAR(l[i], i == 0 || i == 8 ? .5 : i == 24 ? .125 : 0);
                 NEAR(r[i], i == 16 ? .25 : 0);
             }
             return true;
         });
    test("Дробное время",
         []() -> bool
         {
             PingPong p;
             REQUIRE(p.prepare(8000) && p.set(1.0625, 0, .5));
             float x[20] = {0, 1};
             StereoView v;
             v.packed(x, 10);
             p.process(v);
             NEAR(x[17], .25);
             NEAR(x[19], .25);
             NEAR(x[16], 0);
             return true;
         });
    test("Сглаживание через callback",
         []() -> bool
         {
             PingPong p;
             REQUIRE(p.prepare(48000));
             float x[] = {1, 1, 1, 1, 1, 1, 1, 1};
             StereoView v;
             v.packed(x, 4);
             for (int i = 0; i < 4; i++)
             {
                 REQUIRE(p.set(250, .4, 1));
                 p.process(v.slice(i, 1));
             }
             SIGNAL(x, .375, .375, .25, .25, .125, .125, 0, 0);
             return true;
         });
    test("Смена частоты и очистка",
         []() -> bool
         {
             PingPong p;
             REQUIRE(p.prepare(16000) && p.set(1, 0, .5));
             float l[17] = {1}, r[17] = {};
             StereoView v;
             v.planar(l, r, 17);
             p.process(v);
             NEAR(l[16], .5);
             p.reset();
             l[0] = l[16] = 0;
             p.process(v);
             NEAR(l[15], 0);
             NEAR(l[16], 0);
             return true;
         });
    test("Недопустимые параметры",
         []() -> bool
         {
             PingPong p;
             REQUIRE(!p.set(20, 0, 0) && !p.prepare(1));
             REQUIRE(p.prepare(48000) && p.set(1000, .9f, 1));
             REQUIRE(!p.set(NAN, 0, 0) && !p.set(0, 0, 0) && !p.set(1, .91, 0) &&
                     !p.set(1, 0, -1));
             return true;
         });
    return summary();
}
