#include "Interpolate.h"
#include "../../include/check.h"
#include <limits>

int main()
{
    test("Целая позиция и обе стороны склона", [] {
        float x[] = {0, 1, -.5f};
        RT(NEAR(readLinear(x, 3, 1, false), 1));
        NEAR(readLinear(x, 3, .25, false), .25);
        NEAR(readLinear(x, 3, 1.25, true), .625);
        SIGNAL(x, 0, 1, -.5);
        return true;
    });
    test("Последний сосед зависит от режима", [] {
        float x[] = {1, 0, -1};
        NEAR(readLinear(x, 3, 2.75, false), -.25);
        NEAR(readLinear(x, 3, 2.75, true), .5);
        NEAR(readLinear(x, 3, 3, false), 0);
        NEAR(readLinear(x, 3, 3, true), 1);
        return true;
    });
    test("Отрицательные позиции и несколько оборотов", [] {
        float x[] = {1, -1, 0};
        NEAR(readLinear(x, 3, -.25, false), 0);
        NEAR(readLinear(x, 3, -.25, true), .75);
        NEAR(readLinear(x, 3, -3000.25, true), .75);
        NEAR(readLinear(x, 3, 3000.25, true), .5);
        NEAR(readLinear(x, 3, -1e-20, true), 1);
        return true;
    });
    test("Один сэмпл", [] {
        float x = -.8f;
        NEAR(readLinear(&x, 1, .5, false), -.4);
        NEAR(readLinear(&x, 1, 77.5, true), -.8);
        return true;
    });
    test("Нечисловые позиции и пустота", [] {
        float a = 1;
        for (bool loop : {false, true})
        {
            NEAR(readLinear(nullptr, 1, .1, loop), 0);
            NEAR(readLinear(&a, 0, .1, loop), 0);
            for (double t : {NAN, INFINITY, -INFINITY})
                NEAR(readLinear(&a, 1, t, loop), 0);
        }
        NEAR(readLinear(&a, 1, std::numeric_limits<double>::max(), false), 0);
        return true;
    });
    test("Дробная сетка через границу", [] {
        float x[] = {1, -1};
        for (int i = -512; i <= 512; ++i)
        {
            double t = i / 32.0;
            double p = std::abs(std::remainder(t, 2.0));
            RT(NEAR(readLinear(x, 2, t, true), 1 - 2 * p));
        }
        return true;
    });
    return summary();
}
