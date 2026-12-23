#include "Compressor.h"
#include "../../include/check.h"

int main()
{
    test("Порог, знак и панорама",
         []() -> bool
         {
             Compressor c;
             REQUIRE(c.configure(48000, -12, 4, 0, 0));
             float x[] = {.1, -.1, .5, -1};
             StereoView v;
             v.packed(x, 2);
             RT(c.process(v));
             NEAR(c.reductionDb(), 9);
             SIGNAL(x, .1, -.1, .17740669, -.35481339);
             return true;
         });
    test("Атака сквозь границу",
         []() -> bool
         {
             Compressor c;
             REQUIRE(c.configure(1000, -20, 2, 1.44269504, 0));
             float x[] = {1, 1, 1, 1};
             StereoView v;
             v.packed(x, 2);
             c.process(v.slice(0, 1));
             NEAR(c.reductionDb(), 5);
             c.process({});
             c.process(v.slice(1, 1));
             NEAR(c.reductionDb(), 7.5);
             NEAR(x[2], pow(10., -7.5 / 20));
             return true;
         });
    test("Отпускание в тишине",
         []() -> bool
         {
             Compressor c;
             REQUIRE(c.configure(1000, -20, 2, 0, 1.44269504));
             float x[] = {1, 0, 0, 0, 0, 0};
             StereoView v;
             v.packed(x, 3);
             c.process(v);
             NEAR(c.reductionDb(), 2.5);
             c.reset();
             NEAR(c.reductionDb(), 0);
             return true;
         });
    test("Единичное отношение",
         []() -> bool
         {
             Compressor c;
             float x[] = {3, -2};
             StereoView v;
             v.packed(x, 1);
             c.process(v);
             REQUIRE(c.configure(48000, -80, 1, 0, 0));
             c.process(v);
             SIGNAL(x, 3, -2);
             return true;
         });
    test("Настройки и сохранение редукции",
         []() -> bool
         {
             Compressor c;
             REQUIRE(c.configure(48000, -20, 2, 0, 0));
             float x[] = {1, 1};
             StereoView v;
             v.packed(x, 1);
             c.process(v);
             REQUIRE(!c.configure(0, 0, 1, 1, 1) && !c.configure(48000, 1, 2, 0, 0) &&
                     !c.configure(48000, 0, .5, 0, 0) && !c.configure(48000, 0, 2, NAN, 0));
             NEAR(c.reductionDb(), 10);
             REQUIRE(c.configure(48000, -10, 3, 0, 1));
             NEAR(c.reductionDb(), 10);
             return true;
         });
    return summary();
}
