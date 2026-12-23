#include "Master.h"
#include "../../include/check.h"

int main()
{
    test("Общий пик стерео",
         []() -> bool
         {
             Wave w;
             Bytes b;
             Clip c;
             REQUIRE(w.write({44100, 2, {.25, -.5, .125, 0}}, b));
             REQUIRE(Master{}.run(b, b, 0, 0, 0));
             REQUIRE(w.read(b, c) && c.rate == 44100 && c.channels == 2 &&
                     c.samples.size() == 4);
             SIGNAL(c.samples, .5, -1, .25, 0);
             return true;
         });
    test("Фейды по кадрам",
         []() -> bool
         {
             Wave w;
             Bytes b;
             Clip c;
             REQUIRE(w.write({48000, 2, {1, -1, 1, -1, 1, -1, 1, -1}}, b));
             REQUIRE(Master{}.run(b, b, -6.020599913, 3, 1));
             REQUIRE(w.read(b, c) && c.samples.size() == 8);
             SIGNAL(c.samples, 0, 0, .25, -.25, .5, -.5, 0, 0);
             return true;
         });
    test("Пересечение и порядок",
         []() -> bool
         {
             Wave w;
             Bytes b;
             Clip c;
             REQUIRE(w.write({48000, 1, {1, 1, 1, 1, 1}}, b));
             REQUIRE(Master{}.run(b, b, -6.020599913, SIZE_MAX, 5));
             REQUIRE(w.read(b, c) && c.samples.size() == 5);
             SIGNAL(c.samples, 0, .375, .5, .375, 0);
             return true;
         });
    test("Тишина, пустота и один кадр",
         []() -> bool
         {
             Wave w;
             for (int n : {0, 1, 10})
             {
                 Bytes b;
                 Clip c;
                 REQUIRE(w.write({48000, 1, std::vector<float>(n, n == 1 ? 1 : 0)}, b));
                 REQUIRE(Master{}.run(b, b, 0, 3, 2));
                 REQUIRE(w.read(b, c) && c.samples == std::vector<float>(n));
             }
             return true;
         });
    test("Выход при ошибке",
         []() -> bool
         {
             Master m;
             Bytes b, out = {1, 2};
             REQUIRE(!m.run(b, out, -3, 0, 0));
             REQUIRE(Wave{}.write({48000, 1, {1}}, b));
             for (double t : {1., -91., double(NAN)})
                 REQUIRE(!m.run(b, out, t, 0, 0));
             REQUIRE(out == Bytes{1, 2});
             return true;
         });
    return summary();
}
