#include "Meter.h"
#include "../../include/check.h"

int main()
{
    test("Старт и пустой блок",
         []() -> bool
         {
             Meter m;
             m.push(nullptr, 0);
             REQUIRE(!m.count());
             NEAR(m.rms(), 0);
             NEAR(m.peak(), 0);
             NEAR(m.rmsDb(), -120);
             return true;
         });
    test("Разные длины",
         []() -> bool
         {
             Meter m;
             float a[] = {-2, 0, 0, 0};
             m.push(a, 1);
             m.push(a + 1, 3);
             NEAR(m.rms(), 1);
             NEAR(m.rmsDb(), 0);
             NEAR(m.peak(), 2);
             REQUIRE(m.count() == 4);
             return true;
         });
    test("Граница клиппинга",
         []() -> bool
         {
             Meter m;
             float a[] = {-1, 1, -1.1f, 1.001f, NAN, INFINITY, -INFINITY};
             RT(m.push(a, 7));
             REQUIRE(m.count() == 4);
             REQUIRE(m.clipped() == 2);
             NEAR(m.peak(), 1.1);
             return true;
         });
    test("Децибелы и очистка",
         []() -> bool
         {
             Meter m;
             float a[] = {.5f, -.5f, 3};
             m.push(a, 2);
             NEAR(m.rmsDb(), -6.0205999);
             m.push(a + 2, 1);
             m.reset();
             REQUIRE(!m.clipped() && !m.count());
             NEAR(m.peak(), 0);
             NEAR(m.rms(), 0);
             return true;
         });
    test("Широкий аккумулятор",
         []() -> bool
         {
             Meter m;
             float a[] = {1e30f, 1e-8f};
             m.push(a, 1);
             NEAR(m.rms() / 1e30, 1);
             m.reset();
             m.push(a + 1, 1);
             NEAR(m.rmsDb(), -120);
             return true;
         });
    return summary();
}
