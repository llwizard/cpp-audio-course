#include "Simd.h"
#include "../../include/check.h"

int main()
{
    test("Одна четвёрка, без ограничения уровня", [] {
        float a[] = {1, -1, 0, -.5f}, b[] = {.5f, -1, 1, .5f};
        RT(REQUIRE(mix4(a, b, 4, 2)));
        SIGNAL(a, 2, -3, 2, .5);
        SIGNAL(b, .5, -1, 1, .5);
        return true;
    });
    test("Невыровненные указатели и хвост", [] {
        alignas(16) float a[] = {7, 0, 0, 0, 0, 0, 0, 0, 8};
        alignas(16) float b[] = {1, 1, .1f, .2f, .3f, .4f, .5f, .6f, .7f};
        REQUIRE(mix4(a+1, b+2, 7, -2));
        SIGNAL(a, 7, -.2, -.4, -.6, -.8, -1, -1.2, -1.4, 8);
        return true;
    });
    test("Короткие блоки и ноль", [] {
        float a[] = {1, 1, 1}, b[] = {.5f, .5f, .5f};
        REQUIRE(mix4(nullptr, nullptr, 0, 1));
        REQUIRE(mix4(a, b, 3, 0));
        SIGNAL(a, 1, 1, 1);
        REQUIRE(mix4(a, b, 1, .5f));
        SIGNAL(a, 1.25, 1, 1);
        REQUIRE(mix4(a, b, 2, -1));
        SIGNAL(a, .75, .5, 1);
        return true;
    });
    test("Неверные параметры", [] {
        float a = 1, b = .5;
        for (float g : {NAN, INFINITY, -INFINITY, -2.01f, 2.01f})
            REQUIRE(!mix4(&a, &b, 1, g));
        REQUIRE(!mix4(nullptr, &b, 1, 1));
        REQUIRE(!mix4(&a, nullptr, 1, 1));
        REQUIRE(!mix4(nullptr, nullptr, 0, NAN));
        REQUIRE(a == 1 && b == .5f);
        return true;
    });
    test("Каждая длина от 1 до 257 без запаса справа", [] {
        for (size_t n = 1; n <= 257; ++n)
        {
            std::vector<float> a(n), b(n);
            for (size_t i = 0; i < n; ++i)
            {
                a[i] = std::sin(i*.1);
                b[i] = std::cos(i*.3);
            }
            const auto before = a, src = b;
            RT(REQUIRE(mix4(a.data(), b.data(), n, -.7f)));
            for (size_t i = 0; i < n; ++i)
            {
                NEAR(a[i], before[i] - .7f*src[i]);
                REQUIRE(b[i] == src[i]);
            }
        }
        return true;
    });
    return summary();
}
