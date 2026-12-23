#include "Mixer.h"
#include "../../include/check.h"

int main()
{
    test("Тишина и центр",
         []() -> bool
         {
             Mixer m;
             float a[] = {1, 1, 1, 1}, x[] = {1};
             StereoView v;
             v.packed(a, 2);
             m.mix(v);
             SIGNAL(a, 0, 0, 0, 0);
             REQUIRE(m.send(0, x, 1));
             m.mix(v);
             SIGNAL(a, .70710678, .70710678, 0, 0);
             return true;
         });
    test("Два источника разных длин",
         []() -> bool
         {
             Mixer m;
             float a[4] = {}, x[] = {1, 2, 3}, y[] = {-2};
             StereoView v;
             v.packed(a, 2);
             REQUIRE(m.config(0, 2, -1, false) && m.config(7, .5, 1, false));
             REQUIRE(m.send(0, x, 3) && m.send(7, y, 1));
             RT(m.mix(v));
             SIGNAL(a, 2, -1, 4, 0);
             REQUIRE(!m.pending());
             return true;
         });
    test("Все слоты без насыщения",
         []() -> bool
         {
             Mixer m;
             float a[2] = {}, x = 1;
             StereoView v;
             v.packed(a, 1);
             for (int i = 0; i < 8; i++)
             {
                 REQUIRE(m.config(i, 1, 1, i == 6) && m.send(i, &x, 1));
             }
             REQUIRE(m.pending() == 8);
             m.mix(v);
             SIGNAL(a, 0, 7);
             m.mix(v);
             SIGNAL(a, 0, 0);
             return true;
         });
    test("Замена и ошибки",
         []() -> bool
         {
             Mixer m;
             float a[2] = {}, x[] = {1, 3};
             StereoView v;
             v.packed(a, 1);
             REQUIRE(m.config(3, 1, -1, false) && m.send(3, x, 1) && m.send(3, x + 1, 1));
             REQUIRE(!m.send(8, x, 1) && !m.send(3, nullptr, 1) && !m.send(3, x, 0));
             REQUIRE(!m.config(3, -1, 1, true) && !m.config(3, 1, NAN, true) &&
                     !m.config(3, 1, 1.1, true) && !m.config(8, 1, 0, false));
             REQUIRE(m.pending() == 1);
             m.mix(v);
             SIGNAL(a, 3, 0);
             return true;
         });
    test("Пустой блок и сохранение настроек",
         []() -> bool
         {
             Mixer m;
             float a[2] = {}, x = 2;
             StereoView v;
             v.packed(a, 1);
             REQUIRE(m.config(1, 2, 0, false) && m.send(1, &x, 1));
             m.mix({});
             REQUIRE(!m.pending());
             REQUIRE(m.send(1, &x, 1));
             m.mix(v);
             SIGNAL(a, 2.828427, 2.828427);
             return true;
         });
    return summary();
}
