#include "Player.h"
#include "../../include/check.h"
int main()
{
    test("Нули в записи и нулевое дополнение",
         []()
         {
             Player p;
             int16_t a[] = {7, 0, 9}, x[] = {1, 1, 1, 1, 1};
             REQUIRE(p.load(a, 3, AudioFormat{}));
             REQUIRE(p.render(x, 5) == 3 && p.position() == 3);
             SIGNAL(x, 7, 0, 9, 0, 0);
             REQUIRE(p.render(x, 5) == 0);
             SIGNAL(x, 0, 0, 0, 0, 0);
             return true;
         });
    test("Владелец данных и формата",
         []()
         {
             Player p;
             AudioFormat f;
             REQUIRE(f.configure(8000, 2));
             int16_t a[] = {10, 11, 20, 21, 30, 31}, x[4] = {};
             REQUIRE(p.load(a, 6, f));
             a[4] = 0;
             REQUIRE(f.configure(48000, 1));
             REQUIRE(p.frames() == 3 && p.seek(2) && !p.seek(4));
             CLOSE(p.duration(), 3. / 8000, 1e-12);
             REQUIRE(p.render(x, 4) == 1 && p.position() == 3);
             SIGNAL(x, 30, 31, 0, 0);
             return true;
         });
    test("Короткий цикл и точное попадание в конец",
         []()
         {
             Player p;
             AudioFormat f;
             int16_t a[] = {1, 2, 3, 4}, x[10] = {};
             REQUIRE(f.configure(48000, 2) && p.load(a, 4, f));
             RT(REQUIRE(p.seek(2)); p.loop(true);
                REQUIRE(p.render(x, 10) == 5 && p.position() == 1););
             SIGNAL(x, 1, 2, 3, 4, 1, 2, 3, 4, 1, 2);
             REQUIRE(p.render(x, 2) == 1 && p.position() == 0);
             SIGNAL(x, 3, 4);
             return true;
         });
    test("Некорректный блок и замена записи",
         []()
         {
             AudioFormat f;
             Player p;
             int16_t a[] = {1, 2, 3, 4}, x[] = {8, 8, 8, 8};
             REQUIRE(f.configure(48000, 2) && p.load(a, 4, f) && p.seek(1));
             p.loop(true);
             REQUIRE(!p.load(a, 3, f) && !p.load(nullptr, 2, f) && !p.load(a, 1048578, f));
             REQUIRE(!p.render(x, 3) && !p.render(nullptr, 2) && !p.render(x, 0) &&
                     p.position() == 1);
             SIGNAL(x, 8, 8, 8, 8);
             REQUIRE(p.render(x, 4) == 2);
             SIGNAL(x, 3, 4, 1, 2);
             REQUIRE(p.load(a, 2, f) && p.position() == 0 && p.render(x, 4) == 1);
             SIGNAL(x, 1, 2, 0, 0);
             return true;
         });
    test("Пустота в режиме цикла",
         []()
         {
             Player p;
             int16_t x[] = {1, 2};
             REQUIRE(p.render(x, 2) == 0);
             SIGNAL(x, 0, 0);
             REQUIRE(p.load(nullptr, 0, AudioFormat{}));
             p.loop(true);
             x[1] = 7;
             REQUIRE(p.render(x, 2) == 0 && !p.position() && !p.frames());
             SIGNAL(x, 0, 0);
             return true;
         });
    test("Один блок и три части",
         []()
         {
             Player p;
             int16_t a[] = {3, -4, 5, 6, 9}, x[12] = {}, y[12] = {};
             REQUIRE(p.load(a, 5, AudioFormat{}));
             p.loop(true);
             Player split = p;
             REQUIRE(p.render(x, 12) == 12);
             for (int i = 0; i < 3; i++)
                 REQUIRE(split.render(y + i * 4, 4) == 4);
             SIGNAL(x, 3, -4, 5, 6, 9, 3, -4, 5, 6, 9, 3, -4);
             REQUIRE(std::equal(x, x + 12, y) && split.position() == 2 && p.position() == 2);
             return true;
         });
    return summary();
}
