#include "Cycle.h"
#include "../../include/check.h"
#include <numbers>

int main()
{
    test("48 кГц, 96 точек и дробная частота",
         []()
         {
             NEAR(toneHz(48000, 96), 500);
             NEAR(toneHz(44100, 96), 459.375);
             NEAR(toneHz(0, 4), 0);
             NEAR(toneHz(48000, 0), 0);
             return true;
         });
    test("Один период с повторами",
         []()
         {
             const float wave[] = {0, 1, 0, -1};
             float out[9] = {};
             REQUIRE(repeatCycle(wave, 4, 0, out, 9) == 1);
             SIGNAL(out, 0, 1, 0, -1, 0, 1, 0, -1, 0);
             return true;
         });
    test("Два блока с продолжением фазы",
         []()
         {
             float t[] = {.5f, -.5f, 1}, out[7] = {};
             auto next = repeatCycle(t, 3, 2, out, 2);
             REQUIRE(next == 1);
             REQUIRE(repeatCycle(t, 3, next, out + 2, 5) == 0);
             SIGNAL(out, 1, .5, -.5, 1, .5, -.5, 1);
             return true;
         });
    test("Края буфера и очень большой старт",
         []()
         {
             float t[] = {1, 2, 3, 4}, out[] = {8, 8, 8, 8};
             REQUIRE(repeatCycle(t, 4, SIZE_MAX, out + 1, 2) == 1);
             SIGNAL(out, 8, 4, 1, 8);
             return true;
         });
    test("Пустой запрос и плохие указатели",
         []()
         {
             float t[] = {1, 2, 3}, x = 7;
             REQUIRE(repeatCycle(t, 3, 5, nullptr, 0) == 2);
             REQUIRE(!repeatCycle(nullptr, 3, 2, &x, 1) && !repeatCycle(t, 0, 2, &x, 1) &&
                     !repeatCycle(t, 3, 2, nullptr, 1));
             NEAR(x, 7);
             return true;
         });
    test("Секунда по 127 отсчётов без выделений",
         []()
         {
             float t[96], x[127];
             for (int i = 0; i < 96; i++)
                 t[i] = std::sin(2 * std::numbers::pi * i / 96);
             size_t start = 0;
             unsigned periods = 0;
             for (size_t i = 0; i < 48000; i += 127)
             {
                 auto n = std::min<size_t>(127, 48000 - i);
                 RT(start = repeatCycle(t, 96, start, x, n));
                 for (size_t j = 0; j < n; j++)
                 {
                     NEAR(x[j], t[(i + j) % 96]);
                     if (x[j] > .01f && x[j] < .08f && ((i + j) % 96) == 1)
                         periods++;
                 }
             }
             REQUIRE(start == 0 && periods == 500);
             return true;
         });
    return summary();
}
