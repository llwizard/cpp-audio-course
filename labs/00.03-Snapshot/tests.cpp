#include "Snapshot.h"
#include "../../include/check.h"
static Snapshot capture()
{
    const int16_t local[] = {-11, 12, 13};
    Snapshot s;
    s.assign(local, 3);
    return s;
}
int main()
{
    test("Массив уже вышел из области видимости",
         []()
         {
             const Snapshot s = capture();
             REQUIRE(s.size() == 3 && s.data());
             SIGNAL(s.data(), -11, 12, 13);
             return true;
         });
    test("Независимые копии и самоприсваивание",
         []()
         {
             Snapshot a = capture(), b = a, c;
             c = a;
             REQUIRE(a.data() && b.data() && c.data() && a.data() != b.data() &&
                     c.data() != a.data());
             REQUIRE(a.set(1, 99) && b.set(2, 1));
             Snapshot& alias = c;
             c = alias;
             SIGNAL(a.data(), -11, 99, 13);
             SIGNAL(b.data(), -11, 12, 1);
             SIGNAL(c.data(), -11, 12, 13);
             return true;
         });
    test("Источник внутри владельца",
         []()
         {
             Snapshot a = capture();
             REQUIRE(a.data() && a.size() == 3);
             REQUIRE(a.assign(a.data() + 1, 2) && a.size() == 2 && a.data());
             SIGNAL(a.data(), 12, 13);
             return true;
         });
    test("Отказ до изменения памяти",
         []()
         {
             auto a = capture();
             auto p = a.data();
             REQUIRE(p);
             REQUIRE(!a.assign(nullptr, 2) && !a.assign(p, 1048577) &&
                     !a.assign(p, SIZE_MAX));
             REQUIRE(!a.set(3, 8) && !a.crop(2, SIZE_MAX) && !a.crop(SIZE_MAX, 0) &&
                     !a.crop(2, 2));
             REQUIRE(a.data() == p && a.size() == 3);
             SIGNAL(a.data(), -11, 12, 13);
             return true;
         });
    test("Срез и пустой диапазон на конце",
         []()
         {
             Snapshot a = capture();
             REQUIRE(a.crop(1, 2) && a.size() == 2 && a.data());
             SIGNAL(a.data(), 12, 13);
             REQUIRE(a.crop(2, 0) && !a.size() && !a.data());
             REQUIRE(!a.crop(1, 0));
             return true;
         });
    test("Граница длины и очистка",
         []()
         {
             Snapshot a;
             REQUIRE(!a.data() && !a.size());
             std::vector<int16_t> src(1048576, 9);
             REQUIRE(a.assign(src.data(), src.size()) && a.size() == src.size() && a.data());
             src.back() = 0;
             REQUIRE(a.data()[src.size() - 1] == 9);
             a.clear();
             a.clear();
             REQUIRE(!a.size() && !a.data());
             REQUIRE(a.assign(src.data(), 1) && a.assign(nullptr, 0) && !a.data() &&
                     !a.size());
             return true;
         });
    return summary();
}
