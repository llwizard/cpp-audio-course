#include "LowPass.h"
#include "../../include/check.h"

int main()
{
    test("Сквозной режим и настройка",
         []() -> bool
         {
             LowPass f;
             NEAR(f.tick(1), 1);
             REQUIRE(f.set(48000, 1000));
             NEAR(f.tick(0), exp(-6.28318530718 / 48));
             return true;
         });
    test("Отклик при a=0.5",
         []() -> bool
         {
             LowPass f;
             REQUIRE(f.set(1000, 110.317800076));
             float x[] = {1, 0, 0, 0};
             RT(f.process(x, 1); f.process(x + 1, 3));
             SIGNAL(x, .5, .25, .125, .0625);
             return true;
         });
    test("Ошибки не портят память",
         []() -> bool
         {
             LowPass f;
             REQUIRE(f.set(48000, 200));
             f.reset(2);
             REQUIRE(!f.set(8, 4) && !f.set(8, 0) && !f.set(8, NAN) && !f.set(INFINITY, 4));
             NEAR(f.tick(2), 2);
             f.reset();
             NEAR(f.tick(0), 0);
             return true;
         });
    test("DC и устойчивость",
         []() -> bool
         {
             LowPass f;
             REQUIRE(f.set(44100, 100));
             double sum = f.tick(1);
             for (int i = 0; i < 5000; i++)
                 sum += f.tick(0);
             NEAR(sum, 1);
             return true;
         });
    test("Подавление Найквиста",
         []() -> bool
         {
             LowPass f;
             REQUIRE(f.set(48000, 500));
             for (int i = 0; i < 5000; i++)
                 f.tick(i % 2 ? -1 : 1);
             REQUIRE(std::abs(f.tick(1)) < .04);
             return true;
         });
    return summary();
}
