#include "Synth.h"
#include "../../include/check.h"

int main()
{
    test("Некорректные команды",
         []() -> bool
         {
             Synth s;
             float x[] = {1};
             s.render(x, 1);
             NEAR(x[0], 0);
             REQUIRE(!s.noteOn(60, 1) && !s.prepare(8000, 0, 0));
             REQUIRE(s.prepare(48000, 0, 0));
             REQUIRE(!s.noteOn(-1, 1) && !s.noteOn(128, 1) && !s.noteOn(1, NAN) &&
                     !s.noteOn(60, 0) && !s.noteOn(60, 2));
             return true;
         });
    test("Аккорд и уровень",
         []() -> bool
         {
             Synth s;
             REQUIRE(s.prepare(44100, 0, 0));
             float x[128] = {};
             RT(REQUIRE(s.noteOn(69, 1) && s.noteOn(81, .5)); s.render(x, 128));
             for (int i = 0; i < 128; i++)
             {
                 double a = i * 440 * 6.28318530718 / 44100;
                 NEAR(x[i], .25 * (sin(a) + .5 * sin(2 * a)));
             }
             return true;
         });
    test("Огибающая и хвост",
         []() -> bool
         {
             Synth s;
             REQUIRE(s.prepare(48000, 4, 3) && s.noteOn(69, 1));
             float x[5] = {};
             s.render(x, 2);
             NEAR(x[1], .125 * sin(440 * 6.28318530718 / 48000));
             s.noteOff(69);
             s.render(x, 2);
             REQUIRE(s.contains(69));
             s.render(x, 1);
             REQUIRE(!s.voices());
             NEAR(x[0], 0);
             return true;
         });
    test("Вытеснение и повтор",
         []() -> bool
         {
             Synth s;
             REQUIRE(s.prepare(48000, 0, 0));
             for (int n : {60, 61, 62, 63, 60, 64})
                 REQUIRE(s.noteOn(n, 1));
             REQUIRE(s.voices() == 4 && s.contains(60) && !s.contains(61) && s.contains(64));
             s.noteOff(62);
             REQUIRE(s.noteOn(65, 1) && s.contains(63));
             return true;
         });
    test("Блоки и повторная подготовка",
         []() -> bool
         {
             Synth a, b;
             float x[257] = {}, y[257] = {};
             for (auto p : {&a, &b})
                 REQUIRE(p->prepare(48000, 25, 4) && p->noteOn(70, .6));
             a.render(x, 257);
             b.render(y, 13);
             b.render(nullptr, 0);
             b.render(y + 13, 244);
             for (int i = 0; i < 257; i++)
                 NEAR(x[i], y[i]);
             REQUIRE(!a.prepare(0, 0, 0) && a.voices() == 1);
             REQUIRE(a.prepare(44100, 1, 1) && !a.voices());
             return true;
         });
    return summary();
}
