#include "Stereo.h"
#include "../../include/check.h"

int main()
{
    test("Три кадра и свободное место", [] {
        float l[] = {1, -.2f, 0}, r[] = {-1, .2f, .8f};
        float dst[] = {0, 0, 0, 0, 0, 0, 9};
        RT(REQUIRE(interleave(l, r, 3, dst, 7)));
        SIGNAL(dst, 1, -1, -.2, .2, 0, .8, 9);
        SIGNAL(l, 1, -.2, 0);
        SIGNAL(r, -1, .2, .8);
        return true;
    });
    test("Разбор без изменения входа и хвостов", [] {
        float x[] = {1, 4, 2, 5, 3, 6};
        float l[] = {0, 0, 0, 7}, r[] = {0, 0, 0, 8};
        RT(REQUIRE(deinterleave(x, 6, l, r, 4)));
        SIGNAL(l, 1, 2, 3, 7);
        SIGNAL(r, 4, 5, 6, 8);
        SIGNAL(x, 1, 4, 2, 5, 3, 6);
        return true;
    });
    test("Ноль и один кадр", [] {
        REQUIRE(interleave(nullptr, nullptr, 0, nullptr, 0));
        REQUIRE(deinterleave(nullptr, 0, nullptr, nullptr, 0));
        float a = -.5, b = .25, dst[2] = {}, l = 0, r = 0;
        REQUIRE(interleave(&a, &b, 1, dst, 2));
        SIGNAL(dst, -.5, .25);
        REQUIRE(deinterleave(dst, 2, &l, &r, 1));
        NEAR(l, a);
        NEAR(r, b);
        return true;
    });
    test("Мало места или переполнение при упаковке", [] {
        float a[] = {1, 2}, b[] = {3, 4}, dst[] = {7, 8, 9, 10};
        REQUIRE(!interleave(a, b, 2, dst, 3));
        REQUIRE(!interleave(a, b, SIZE_MAX / 2 + 1, dst, 4));
        REQUIRE(!interleave(nullptr, b, 2, dst, 4));
        REQUIRE(!interleave(a, nullptr, 2, dst, 4));
        REQUIRE(!interleave(a, b, 2, nullptr, 4));
        SIGNAL(dst, 7, 8, 9, 10);
        return true;
    });
    test("Неполная пара и отказ до записи обоих выходов", [] {
        float x[] = {1, 2, 3, 4}, l[] = {7, 8}, r[] = {9, 10};
        REQUIRE(!deinterleave(x, 3, l, r, 2));
        REQUIRE(!deinterleave(x, 4, l, r, 1));
        REQUIRE(!deinterleave(nullptr, 4, l, r, 2));
        REQUIRE(!deinterleave(x, 4, nullptr, r, 2));
        REQUIRE(!deinterleave(x, 4, l, nullptr, 2));
        SIGNAL(l, 7, 8);
        SIGNAL(r, 9, 10);
        return true;
    });
    test("Обратимость для разных размеров блока", [] {
        float l[65], r[65], dst[130] = {}, a[65] = {}, b[65] = {};
        for (int i = 0; i < 65; ++i)
        {
            l[i] = i / 65.f;
            r[i] = -1.f + i / 128.f;
        }
        for (size_t n = 1; n <= 65; ++n)
        {
            RT(REQUIRE(interleave(l, r, n, dst, 2 * n)));
            RT(REQUIRE(deinterleave(dst, 2 * n, a, b, n)));
            for (size_t i = 0; i < n; ++i)
            {
                NEAR(dst[2 * i], l[i]);
                NEAR(dst[2 * i + 1], r[i]);
                NEAR(a[i], l[i]);
                NEAR(b[i], r[i]);
            }
        }
        return true;
    });
    return summary();
}
