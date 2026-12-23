#include "StereoView.h"
#include "../../include/check.h"

int main()
{
    test("Адреса planar",
         []() -> bool
         {
             float a[3] = {}, b[3] = {};
             StereoView v;
             v.planar(a, b, 3);
             REQUIRE(v.at(1, 2) == b + 2);
             REQUIRE(v.at(0, 0) == a);
             REQUIRE(!v.at(2, 0) && !v.at(0, 3));
             return true;
         });
    test("Вложенный вид пишет в оригинал",
         []() -> bool
         {
             float a[] = {1, 2, 3, 4, 5, 6, 7, 8};
             StereoView v;
             v.packed(a, 4);
             auto w = v.slice(1, 3).slice(1, 1);
             REQUIRE(w.size() == 1);
             RT(w.matrix(0, 1, 1, 0));
             SIGNAL(a, 1, 2, 3, 4, 6, 5, 7, 8);
             return true;
         });
    test("Mid/side и обратное преобразование",
         []() -> bool
         {
             float a[] = {1, -1}, b[] = {1, 1};
             StereoView v;
             v.planar(a, b, 2);
             v.matrix(.5, .5, .5, -.5);
             SIGNAL(a, 1, 0);
             SIGNAL(b, 0, -1);
             v.matrix(1, 1, 1, -1);
             SIGNAL(a, 1, -1);
             SIGNAL(b, 1, 1);
             return true;
         });
    test("Бракованный диапазон",
         []() -> bool
         {
             float a[6] = {};
             StereoView v;
             v.packed(a, 3);
             REQUIRE(v.size() == 3);
             REQUIRE(!v.slice(1, SIZE_MAX).size());
             REQUIRE(!v.slice(SIZE_MAX, 3).size());
             REQUIRE(!v.slice(3, 0).at(0, 0));
             REQUIRE(v.slice(2, 1).at(1, 0) == a + 5);
             return true;
         });
    test("Перепривязка и сброс",
         []() -> bool
         {
             StereoView v;
             float a[2] = {};
             v.packed(a, 1);
             v.planar(a, nullptr, 1);
             REQUIRE(!v.size());
             v.packed(nullptr, 2);
             REQUIRE(!v.at(0, 0));
             v.matrix(1, 2, 3, 4);
             return true;
         });
    return summary();
}
