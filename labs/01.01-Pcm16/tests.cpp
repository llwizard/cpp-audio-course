#include "Pcm16.h"
#include "../../include/check.h"

int main()
{
    test("Края и единичный шаг",
         []() -> bool
         {
             Pcm16 c;
             int16_t s[] = {-32768, -1, 0, 1, 32767};
             float d[6] = {};
             d[5] = 12;
             REQUIRE(c.decode(s, 5, d, 6));
             SIGNAL(d, -1, -1. / 32768, 0, 1. / 32768, 32767. / 32768, 12);
             return true;
         });
    test("Половины, насыщение и хвост",
         []() -> bool
         {
             Pcm16 c;
             float s[] = {-2, -.5f, -.5f / 32768, .5f / 32768, .99999f, 1, 3};
             int16_t d[8] = {};
             d[7] = 19;
             REQUIRE(c.encode(s, 7, d, 8));
             SIGNAL(d, -32768, -16384, -1, 1, 32767, 32767, 32767, 19);
             return true;
         });
    test("Нечисла",
         []() -> bool
         {
             Pcm16 c;
             float s[] = {NAN, INFINITY, -INFINITY};
             int16_t d[3] = {};
             REQUIRE(c.encode(s, 3, d, 3));
             SIGNAL(d, 0, 32767, -32768);
             return true;
         });
    test("Нулевой блок",
         []() -> bool
         {
             Pcm16 c;
             REQUIRE(c.decode(nullptr, 0, nullptr, 0));
             REQUIRE(c.encode(nullptr, 0, nullptr, 0));
             return true;
         });
    test("Отказ до первой записи",
         []() -> bool
         {
             Pcm16 c;
             int16_t a[] = {7, 8};
             float b[] = {3, 4};
             REQUIRE(!c.encode(b, 2, a, 1));
             REQUIRE(!c.decode(a, 2, b, 1));
             REQUIRE(!c.encode(nullptr, 1, a, 2));
             REQUIRE(!c.decode(a, 1, nullptr, 2));
             REQUIRE(!c.encode(b, 1, nullptr, 1));
             REQUIRE(!c.decode(nullptr, 1, b, 1));
             SIGNAL(a, 7, 8);
             SIGNAL(b, 3, 4);
             return true;
         });
    test("Все 65536 кодов без потерь и new",
         []() -> bool
         {
             Pcm16 c;
             std::vector<int16_t> a(65536), b(65536);
             std::vector<float> f(65536);
             for (int i = 0; i < 65536; i++)
                 a[i] = i - 32768;
             RT(REQUIRE(c.decode(a.data(), a.size(), f.data(), f.size()));
                REQUIRE(c.encode(f.data(), f.size(), b.data(), b.size())););
             REQUIRE(a == b);
             return true;
         });
    return summary();
}
