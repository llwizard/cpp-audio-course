#include "Playback.h"
#include "../../include/check.h"
#include <numbers>

int main()
{
    test("Обычная скорость и тишина",
         []()
         {
             Playback s;
             float a[] = {1, 2, 3}, x[5] = {9, 9, 9, 9, 9};
             playBlock(s, a, 3, x, 5);
             SIGNAL(x, 1, 2, 3, 0, 0);
             NEAR(s.position, 3);
             return true;
         });
    test("Вдвое быстрее",
         []()
         {
             Playback s;
             float a[] = {1, 2, 3, 4, 5}, x[4] = {};
             REQUIRE(setSpeed(s, 2, false));
             playBlock(s, a, 5, x, 4);
             SIGNAL(x, 1, 3, 5, 0);
             NEAR(s.position, 5);
             return true;
         });
    test("Полшага и смена блока",
         []()
         {
             Playback s;
             float a[] = {2, 6}, x[5] = {};
             REQUIRE(setSpeed(s, .5, false));
             RT(playBlock(s, a, 2, x, 1); playBlock(s, a, 2, x + 1, 4));
             SIGNAL(x, 2, 4, 6, 3, 0);
             return true;
         });
    test("Шов цикла и остаток",
         []()
         {
             Playback s;
             float a[] = {2, 6}, x[6] = {};
             REQUIRE(setSpeed(s, 1.5, true));
             playBlock(s, a, 2, x, 6);
             SIGNAL(x, 2, 4, 6, 4, 2, 4);
             NEAR(s.position, 1);
             REQUIRE(setSpeed(s, 4, true));
             s.position = 0;
             playBlock(s, a, 1, x, 2);
             SIGNAL(x, 2, 2);
             NEAR(s.position, 0);
             return true;
         });
    test("Смена шага без перемотки",
         []()
         {
             Playback s;
             s.position = .75;
             REQUIRE(setSpeed(s, .25, true));
             for (double step : {0., -1., 4.1, double(NAN)})
                 REQUIRE(!setSpeed(s, step, false));
             NEAR(s.position, .75);
             NEAR(s.step, .25);
             REQUIRE(s.loop);
             return true;
         });
    test("Пустой источник",
         []()
         {
             Playback s;
             s.position = 1;
             float x[] = {1, 1, 1};
             playBlock(s, nullptr, 0, nullptr, 0);
             NEAR(s.position, 1);
             playBlock(s, nullptr, 0, x, 3);
             NEAR(s.position, 0);
             SIGNAL(x, 0, 0, 0);
             return true;
         });
    return summary();
}
