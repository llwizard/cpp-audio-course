#include "Queue.h"
#include "../../include/check.h"

int main()
{
    test("Пустота и peek",
         []() -> bool
         {
             Queue q;
             Event e{8, 4};
             REQUIRE(!q.peek(e) && !q.pop(e) && e.frame == 8 && e.gain == 4);
             REQUIRE(q.push({7, -2}));
             REQUIRE(q.peek(e) && q.peek(e) && q.pop(e) && !q.pop(e));
             REQUIRE(e.frame == 7 && e.gain == -2);
             return true;
         });
    test("Ровно 64",
         []() -> bool
         {
             Queue q;
             RT(for (unsigned i = 0; i < 64;
                     i++) { REQUIRE(q.push({i, 1})); } REQUIRE(!q.push({123, 2})););
             Event e{};
             for (unsigned i = 0; i < 64; ++i)
                 REQUIRE(q.pop(e) && e.frame == i);
             return true;
         });
    test("Обороты кольца",
         []() -> bool
         {
             Queue q;
             Event e{};
             for (unsigned i = 0; i < 20000; i++)
             {
                 REQUIRE(q.push({i, -float(i)}));
                 if (i >= 31)
                     REQUIRE(q.pop(e) && e.frame == i - 31 && e.gain == -float(i - 31));
             }
             return true;
         });
    test("Случайные переходы",
         []() -> bool
         {
             Queue q;
             unsigned first = 0, last = 0, seed = 19;
             Event e{};
             for (int i = 0; i < 50000; ++i)
             {
                 seed = seed * 1664525u + 1013904223u;
                 if (seed >> 31)
                 {
                     bool ok = q.push({last, 0});
                     REQUIRE(ok == (last - first < 64));
                     last += ok;
                 }
                 else
                 {
                     bool ok = q.pop(e);
                     REQUIRE(ok == (first != last));
                     if (ok)
                     {
                         REQUIRE(e.frame == first);
                         ++first;
                     }
                 }
             }
             return true;
         });
    test("Два потока, 200000 сообщений",
         []() -> bool
         {
             Queue q;
             Event probe{};
             REQUIRE(q.push({1, 1}) && q.pop(probe));
             std::atomic<bool> stop = false;
             std::thread t(
                 [&]()
                 {
                     for (unsigned i = 0; i < 200000 && !stop; ++i)
                         while (!stop && !q.push({i, float(i)}))
                             std::this_thread::yield();
                 });
             bool good = true;
             for (unsigned i = 0; i < 200000; i++)
             {
                 Event e{};
                 while (!q.pop(e))
                     std::this_thread::yield();
                 if (e.frame != i || e.gain != float(i))
                 {
                     good = false;
                     break;
                 }
             }
             stop = true;
             t.join();
             REQUIRE(good);
             return true;
         });
    return summary();
}
