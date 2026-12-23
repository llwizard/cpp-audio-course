#include "Cursor.h"
#include "../../include/check.h"

int main()
{
    test("Нулевой диапазон",
         []()
         {
             Cursor c;
             REQUIRE(c.length() == 0 && c.position() == 0 && c.remaining() == 0);
             REQUIRE(c.seek(0) && !c.seek(1) && c.take(5) == 0);
             return true;
         });
    test("Чтение до конца",
         []()
         {
             Cursor c(10);
             const Cursor& state = c;
             REQUIRE(state.length() == 10 && state.remaining() == 10);
             REQUIRE(c.take(4) == 4 && c.position() == 4);
             REQUIRE(c.take(0) == 0 && c.remaining() == 6);
             REQUIRE(c.take(4) == 4 && c.take(4) == 2 && c.take(4) == 0);
             REQUIRE(state.position() == 10 && state.remaining() == 0);
             return true;
         });
    test("Переход назад и отказ без сдвига",
         []()
         {
             Cursor c(8);
             REQUIRE(c.seek(8) && c.take(1) == 0);
             REQUIRE(c.seek(2) && !c.seek(9) && c.position() == 2);
             REQUIRE(c.take(2) == 2 && c.position() == 4);
             return true;
         });
    test("Копия и сброс независимы",
         []()
         {
             Cursor a(12);
             REQUIRE(a.take(3) == 3);
             Cursor b = a;
             REQUIRE(b.take(2) == 2);
             REQUIRE(a.position() == 3 && b.position() == 5);
             a.reset(1);
             REQUIRE(a.position() == 0 && a.length() == 1 && b.remaining() == 7);
             return true;
         });
    test("Граница size_t без выделения памяти",
         []()
         {
             RT(Cursor c(SIZE_MAX); REQUIRE(c.seek(SIZE_MAX - 2)); REQUIRE(
                    c.take(SIZE_MAX) == 2 && c.position() == SIZE_MAX && c.remaining() == 0);
                c.reset(3); REQUIRE(c.seek(1) && c.take(SIZE_MAX) == 2););
             return true;
         });
    test("Повторные переходы по разным длинам",
         []()
         {
             Cursor c;
             for (size_t n = 1; n < 80; ++n)
             {
                 c.reset(n);
                 for (size_t p = 0; p <= n; ++p)
                 {
                     REQUIRE(c.seek(p));
                     const auto request = (p * 7 + n) % 11;
                     const auto actual = std::min(n - p, request);
                     REQUIRE(c.take(request) == actual);
                     REQUIRE(c.position() == p + actual && c.remaining() == n - p - actual);
                 }
             }
             return true;
         });
    return summary();
}
