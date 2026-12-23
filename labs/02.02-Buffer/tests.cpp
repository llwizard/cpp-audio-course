#include "Buffer.h"
#include "../../include/check.h"

int main()
{
    test("Тип и layout",
         []() -> bool
         {
             REQUIRE(!std::is_copy_constructible_v<Buffer> &&
                     !std::is_copy_assignable_v<Buffer>);
             REQUIRE(std::is_nothrow_move_constructible_v<Buffer> &&
                     std::is_nothrow_move_assignable_v<Buffer>);
             Buffer b;
             REQUIRE(!b.size());
             REQUIRE(b.resize(3));
             auto v = b.view();
             REQUIRE(v.at(0, 0));
             REQUIRE(v.at(1, 0) == v.at(0, 0) + 3);
             SIGNAL(v.at(0, 0), 0, 0, 0, 0, 0, 0);
             return true;
         });
    test("Рост и сжатие",
         []() -> bool
         {
             Buffer b;
             REQUIRE(b.resize(2));
             auto v = b.view();
             REQUIRE(v.at(1, 1));
             *v.at(0, 0) = 4;
             *v.at(1, 1) = 7;
             REQUIRE(b.resize(4));
             REQUIRE(b.view().at(0, 0));
             SIGNAL(b.view().at(0, 0), 4, 0, 0, 0, 0, 7, 0, 0);
             REQUIRE(b.resize(1));
             SIGNAL(b.view().at(0, 0), 4, 0);
             return true;
         });
    test("Без лишнего выделения",
         []() -> bool
         {
             Buffer b;
             REQUIRE(b.resize(1));
             auto p = b.view().at(0, 0);
             REQUIRE(p);
             *p = 5;
             RT(REQUIRE(b.resize(1)); REQUIRE(!b.resize(SIZE_MAX));
                REQUIRE(!b.resize(1048577)););
             REQUIRE(b.view().at(0, 0) == p);
             NEAR(*p, 5);
             b.clear();
             NEAR(*p, 0);
             return true;
         });
    test("Передача владения",
         []() -> bool
         {
             Buffer a, b;
             REQUIRE(a.resize(3) && b.resize(1));
             auto p = a.view().at(1, 2);
             REQUIRE(p);
             RT(Buffer c(std::move(a)); REQUIRE(!a.size()); b = std::move(c);
                REQUIRE(!c.view().size()););
             REQUIRE(b.view().at(1, 2) == p);
             Buffer& alias = b;
             b = std::move(alias);
             REQUIRE(b.view().at(1, 2) == p);
             return true;
         });
    test("Повторная инициализация",
         []() -> bool
         {
             Buffer b;
             REQUIRE(b.resize(20));
             REQUIRE(b.resize(0));
             REQUIRE(!b.view().size());
             REQUIRE(b.resize(1));
             REQUIRE(b.view().at(1, 0));
             NEAR(*b.view().at(1, 0), 0);
             return true;
         });
    return summary();
}
