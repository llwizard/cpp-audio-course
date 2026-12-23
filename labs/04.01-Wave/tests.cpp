#include "Wave.h"
#include "../../include/check.h"

static Bytes fixture()
{
    return {'R', 'I', 'F', 'F', 40,  0,   0,   0,   'W', 'A', 'V', 'E', 'f', 'm', 't', ' ',
            16,  0,   0,   0,   1,   0,   1,   0,   64,  31,  0,   0,   128, 62,  0,   0,
            2,   0,   16,  0,   'd', 'a', 't', 'a', 4,   0,   0,   0,   0,   128, 0,   64};
}
int main()
{
    test("Внешний эталон mono",
         []() -> bool
         {
             Wave w;
             Clip c;
             REQUIRE(w.read(fixture(), c));
             REQUIRE(c.channels == 1 && c.rate == 8000 && c.samples.size() == 2);
             SIGNAL(c.samples, -1, .5);
             return true;
         });
    test("Байт в байт",
         []() -> bool
         {
             Bytes b;
             REQUIRE(Wave{}.write({8000, 1, {-1, .5}}, b));
             REQUIRE(b == fixture());
             return true;
         });
    test("Стерео и насыщение",
         []() -> bool
         {
             Wave w;
             Bytes b;
             Clip c;
             REQUIRE(w.write({48000, 2, {2, -2, .25, 0}}, b));
             REQUIRE(w.read(b, c));
             REQUIRE(c.rate == 48000 && c.channels == 2 && c.samples.size() == 4);
             SIGNAL(c.samples, 32767. / 32768, -1, .25, 0);
             return true;
         });
    test("Нечётный JUNK",
         []() -> bool
         {
             auto b = fixture();
             b.insert(b.begin() + 36, {'J', 'U', 'N', 'K', 1, 0, 0, 0, 42, 0});
             b[4] += 10;
             Clip c;
             REQUIRE(Wave{}.read(b, c));
             REQUIRE(c.samples.size() == 2);
             NEAR(c.samples[1], .5);
             return true;
         });
    test("Усечение на каждом байте",
         []() -> bool
         {
             Clip c{44100, 1, {5}};
             auto b = fixture();
             while (!b.empty())
             {
                 b.pop_back();
                 if (b.size() >= 8)
                     b[4] = b.size() - 8;
                 REQUIRE(!Wave{}.read(b, c));
                 REQUIRE(c.rate == 44100 && c.samples.size() == 1);
             }
             return true;
         });
    test("Чужие форматы, битые длины",
         []() -> bool
         {
             Clip c;
             for (int i : {0, 4, 8, 12, 16, 20, 22, 24, 28, 32, 34, 36, 40, 43})
             {
                 auto b = fixture();
                 b[i] ^= 255;
                 REQUIRE(!Wave{}.read(b, c));
             }
             return true;
         });
    test("Пустой звук, дубль data",
         []() -> bool
         {
             Bytes b;
             Clip c;
             REQUIRE(Wave{}.write({192000, 2, {}}, b));
             REQUIRE(b.size() == 44 && Wave{}.read(b, c));
             b.insert(b.end(), {'d', 'a', 't', 'a', 0, 0, 0, 0});
             b[4] += 8;
             REQUIRE(!Wave{}.read(b, c));
             return true;
         });
    test("Отказ без потери выхода",
         []() -> bool
         {
             Bytes b = {9};
             REQUIRE(!Wave{}.write({48000, 2, {1}}, b));
             REQUIRE(!Wave{}.write({7999, 1, {}}, b));
             REQUIRE(!Wave{}.write({48000, 0, {}}, b));
             REQUIRE(b == Bytes{9});
             return true;
         });
    return summary();
}
