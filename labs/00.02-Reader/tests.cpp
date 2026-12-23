#include "Reader.h"
#include "../../include/check.h"
int main()
{
    test("Пустой источник не меняет выход",
         []()
         {
             Reader r;
             int16_t x = 19;
             REQUIRE(r.bind(nullptr, 0) && r.seek(0) && !r.peek(x));
             REQUIRE(r.read(&x, 1) == 0 && x == 19 && r.remaining() == 0);
             return true;
         });
    test("Ноль как значение и повторный peek",
         []()
         {
             Reader r;
             const int16_t a[] = {0, 7};
             int16_t x = 1;
             REQUIRE(r.bind(a, 2));
             const Reader& view = r;
             REQUIRE(view.peek(x) && x == 0 && view.peek(x) && view.remaining() == 2);
             REQUIRE(r.seek(1) && r.peek(x) && x == 7);
             REQUIRE(r.seek(2) && !r.peek(x) && x == 7);
             return true;
         });
    test("Чтение частями и защитные значения",
         []()
         {
             Reader r;
             int16_t a[] = {-32768, 5, 32767}, d[] = {10, 11, 12, 13, 14};
             REQUIRE(r.bind(a, 3) && r.read(d + 1, 2) == 2);
             REQUIRE(r.read(d + 3, 2) == 1 && r.remaining() == 0);
             SIGNAL(d, 10, -32768, 5, 32767, 14);
             return true;
         });
    test("Неверные запросы сохраняют позицию",
         []()
         {
             Reader r;
             int16_t a[] = {9, 4}, x = 0;
             REQUIRE(r.bind(a, 2) && r.seek(1));
             REQUIRE(!r.bind(nullptr, 4) && !r.seek(3));
             REQUIRE(!r.read(nullptr, 1) && !r.read(&x, 0) && x == 0);
             REQUIRE(r.read(&x, 1) == 1 && x == 4);
             return true;
         });
    test("Два курсора и один живой источник",
         []()
         {
             int16_t a[] = {1, 2}, x = 0;
             Reader r;
             RT(REQUIRE(r.bind(a, 2)); Reader b = r; a[0] = 42;
                REQUIRE(b.read(&x, 1) == 1 && x == 42);
                REQUIRE(r.remaining() == 2 && b.remaining() == 1);
                REQUIRE(r.peek(x) && x == 42););
             return true;
         });
    test("Повторная привязка",
         []()
         {
             Reader r;
             int16_t a[] = {8, 3}, b[] = {5}, x = 0;
             REQUIRE(r.bind(a, 2) && r.seek(1) && r.bind(b, 1));
             REQUIRE(r.read(&x, 1) == 1 && x == 5);
             REQUIRE(r.bind(a, 0) && r.remaining() == 0);
             return true;
         });
    return summary();
}
