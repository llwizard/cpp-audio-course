#include "Envelope.h"
#include "../../include/check.h"

int main()
{
    test("Старт и нулевые времена",
         []() -> bool
         {
             Envelope e;
             REQUIRE(!e.active());
             NEAR(e.next(), 0);
             e.on();
             NEAR(e.next(), 1);
             e.off();
             REQUIRE(!e.active());
             return true;
         });
    test("Все участки через блоки",
         []() -> bool
         {
             Envelope e;
             e.configure(2, 2, .5, 2);
             e.on();
             float x[] = {1, 1, 1, 1, 1, 1, 1, 1};
             RT(e.process(x, 3); e.process(x + 3, 2); e.off(); e.process(x + 5, 3));
             SIGNAL(x, .5, 1, .75, .5, .5, .25, 0, 0);
             REQUIRE(!e.active());
             return true;
         });
    test("Ранний off",
         []() -> bool
         {
             Envelope e;
             e.configure(4, 3, .5, 2);
             e.on();
             NEAR(e.next(), .25);
             e.off();
             NEAR(e.next(), .125);
             e.off();
             NEAR(e.next(), 0);
             REQUIRE(!e.active());
             return true;
         });
    test("Повторное нажатие",
         []() -> bool
         {
             Envelope e;
             e.configure(2, 0, 1, 2);
             e.on();
             e.next();
             e.next();
             e.off();
             NEAR(e.next(), .5);
             e.on();
             NEAR(e.next(), .75);
             return true;
         });
    test("Границы sustain",
         []() -> bool
         {
             Envelope e;
             e.configure(0, 0, 3, 1);
             e.on();
             NEAR(e.next(), 1);
             e.configure(1, 0, -1, 0);
             REQUIRE(!e.active());
             e.on();
             NEAR(e.next(), 1);
             NEAR(e.next(), 0);
             REQUIRE(e.active());
             return true;
         });
    return summary();
}
