#include "Automation.h"
#include "../../include/check.h"

int main()
{
    test("Край блока",
         []() -> bool
         {
             Automation a;
             Queue q;
             StereoView v;
             float x[] = {1, 2, 1, 2, 1, 2, 1, 2, 1, 2};
             v.packed(x, 5);
             REQUIRE(q.push({1, 0}));
             a.process(v.slice(0, 1), q);
             Event e{};
             REQUIRE(q.peek(e));
             RT(a.process(v.slice(1, 4), q));
             SIGNAL(x, 1, 2, .75, 1.5, .5, 1, .25, .5, 0, 0);
             REQUIRE(a.position() == 5);
             return true;
         });
    test("Несколько команд",
         []() -> bool
         {
             Automation a;
             Queue q;
             StereoView v;
             float x[] = {1, 1, 1, 1, 1, 1};
             v.packed(x, 3);
             REQUIRE(q.push({0, 5}) && q.push({0, -1}) && q.push({2, 1}));
             a.process(v, q);
             SIGNAL(x, .5, .5, 0, 0, .25, .25);
             return true;
         });
    test("Поздняя команда",
         []() -> bool
         {
             Automation a;
             Queue q;
             StereoView v;
             float x[] = {1, 1};
             v.packed(x, 1);
             a.process(v, q);
             REQUIRE(q.push({0, 5}));
             a.process(v, q);
             NEAR(x[0], 2);
             a.reset();
             REQUIRE(a.position() == 0);
             a.process(v, q);
             NEAR(x[0], 2);
             return true;
         });
    test("Пустой блок",
         []() -> bool
         {
             Automation a;
             Queue q;
             REQUIRE(q.push({0, 0}));
             a.process({}, q);
             Event e{};
             REQUIRE(q.peek(e) && a.position() == 0);
             return true;
         });
    test("Разбиение на подблоки",
         []() -> bool
         {
             Automation a, b;
             Queue q, w;
             StereoView u, v;
             float x[128], y[128];
             std::fill_n(x, 128, 1);
             std::fill_n(y, 128, 1);
             u.packed(x, 64);
             v.packed(y, 64);
             for (unsigned i = 0; i < 64; i += 3)
             {
                 REQUIRE(q.push({i, float(i)}));
                 REQUIRE(w.push({i, float(i)}));
             }
             a.process(u, q);
             for (int i = 0; i < 64; i++)
                 b.process(v.slice(i, 1), w);
             for (int i = 0; i < 128; i++)
                 NEAR(x[i], y[i]);
             return true;
         });
    return summary();
}
