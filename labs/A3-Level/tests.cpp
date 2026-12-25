#include "Level.h"
#include "../../include/check.h"
#include <numbers>

int main()
{
    test("Пик без изменения входа",
         []()
         {
             const float a[] = {.25, -2, 1};
             NEAR(peakOf(a, 3), 2);
             NEAR(peakOf(nullptr, 0), 0);
             return true;
         });
    test("Один коэффициент на весь фрагмент",
         []()
         {
             float a[] = {.25, -2, 1, 7};
             RT(REQUIRE(normalize(a, 3, .8f)));
             SIGNAL(a, .1, -.8, .4, 7);
             REQUIRE(normalize(a, 3, 0));
             SIGNAL(a, 0, 0, 0, 7);
             return true;
         });
    test("Тишина и пустота",
         []()
         {
             float a[3] = {};
             REQUIRE(normalize(a, 3, .5));
             SIGNAL(a, 0, 0, 0);
             REQUIRE(normalize(nullptr, 0, 1));
             fadeEdges(nullptr, 0, 1, 1);
             return true;
         });
    test("Отклонение запроса",
         []()
         {
             float x[] = {2, 1};
             for (float t : {-1.f, 1.1f, NAN})
                 REQUIRE(!normalize(x, 2, t));
             REQUIRE(!normalize(nullptr, 2, .5));
             SIGNAL(x, 2, 1);
             return true;
         });
    test("Переходы по краям",
         []()
         {
             float a[] = {1, -1, 1, -1, 1, -1, 1};
             RT(fadeEdges(a, 7, 3, 1));
             SIGNAL(a, 0, -.5, 1, -1, 1, -1, 0);
             fadeEdges(a, 7, 0, 0);
             SIGNAL(a, 0, -.5, 1, -1, 1, -1, 0);
             return true;
         });
    test("Пересечение и ограничение длины",
         []()
         {
             float a[] = {1, 1, 1, 1, 1};
             fadeEdges(a, 5, SIZE_MAX, 5);
             SIGNAL(a, 0, .1875, .25, .1875, 0);
             float b = 1;
             fadeEdges(&b, 1, 2, 0);
             NEAR(b, 0);
             return true;
         });
    return summary();
}
