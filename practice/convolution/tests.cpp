#include "Convolution.h"
#include "../../include/check.h"

int main()
{
    test("Отражение поверх исходника и хвост", [] {
        float x[] = {1, 2, 3}, h[] = {1, 0, .5f}, y[] = {7, 7, 7, 7, 7, 7};
        RT(REQUIRE(convolve(x, 3, h, 3, y, 6)));
        SIGNAL(y, 1, 2, 3.5, 1, 1.5, 7);
        SIGNAL(x, 1, 2, 3);
        SIGNAL(h, 1, 0, .5);
        return true;
    });
    test("Одиночный импульс воспроизводит IR", [] {
        float x = 1, h[] = {0, 1, -.5f, .25f}, y[4] = {};
        REQUIRE(convolve(&x, 1, h, 4, y, 4));
        SIGNAL(y, 0, 1, -.5, .25);
        REQUIRE(convolve(h, 4, &x, 1, y, 4));
        SIGNAL(y, 0, 1, -.5, .25);
        return true;
    });
    test("Нулевая IR перезаписывает весь результат", [] {
        float x[] = {1, -2}, h[2] = {}, y[] = {3, 3, 3};
        REQUIRE(convolve(x, 2, h, 2, y, 3));
        SIGNAL(y, 0, 0, 0);
        return true;
    });
    test("Пустые записи", [] {
        float x = 1, y = 8;
        REQUIRE(convolve(nullptr, 0, &x, 1, &y, 1));
        REQUIRE(convolve(&x, 1, nullptr, 0, nullptr, 0));
        REQUIRE(convolve(nullptr, 0, nullptr, 0, nullptr, 0));
        REQUIRE(y == 8);
        return true;
    });
    test("Размер, переполнение и указатели до записи", [] {
        float x[] = {1, 2}, h[] = {1, 0}, y[] = {7, 8, 9};
        REQUIRE(!convolve(x, 2, h, 2, y, 2));
        REQUIRE(!convolve(x, SIZE_MAX, h, 2, y, 3));
        REQUIRE(!convolve(x, 2, h, SIZE_MAX, y, 3));
        REQUIRE(!convolve(nullptr, 2, h, 2, y, 3));
        REQUIRE(!convolve(x, 2, nullptr, 2, y, 3));
        REQUIRE(!convolve(x, 2, h, 2, nullptr, 3));
        REQUIRE(!convolve(x, 0, nullptr, 2, nullptr, 0));
        SIGNAL(y, 7, 8, 9);
        return true;
    });
    test("Независимая проверка по выходным сэмплам", [] {
        float x[61], h[13], y[73] = {};
        for (int i = 0; i < 61; ++i) x[i] = std::sin(i * .3);
        for (int i = 0; i < 13; ++i) h[i] = std::cos(i * .7);
        RT(REQUIRE(convolve(x, 61, h, 13, y, 73)));
        for (int i = 0; i < 73; ++i)
        {
            double sum = 0;
            for (int k = 0; k < 13; ++k)
                if (i >= k && i - k < 61) sum += x[i - k] * h[k];
            NEAR(y[i], sum);
        }
        return true;
    });
    return summary();
}
