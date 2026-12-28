#include "Delay.h"
#include "../../include/check.h"

int main()
{
    test("Один повтор через три сэмпла", [] {
        float x[8] = {1}, ring[3] = {};
        size_t pos = 0;
        RT(REQUIRE(processDelay(x, 8, ring, 3, pos, .4f, 0)));
        SIGNAL(x, 1, 0, 0, .4, 0, 0, 0, 0);
        SIGNAL(ring, 0, 0, 0);
        REQUIRE(pos == 2);
        return true;
    });
    test("Хвост переходит в следующий блок", [] {
        float a[] = {1, 0}, b[5] = {}, ring[3] = {};
        size_t pos = 0;
        REQUIRE(processDelay(a, 2, ring, 3, pos, .5f, .5f));
        SIGNAL(a, 1, 0);
        SIGNAL(ring, 1, 0, 0);
        REQUIRE(pos == 2);
        REQUIRE(processDelay(b, 5, ring, 3, pos, .5f, .5f));
        SIGNAL(b, 0, .5, 0, 0, .25);
        SIGNAL(ring, .25, 0, 0);
        REQUIRE(pos == 1);
        return true;
    });
    test("Кольцо из одной ячейки, без клиппинга", [] {
        float x[] = {1, 1, 0, 0, 7}, ring[] = {0};
        size_t pos = 0;
        REQUIRE(processDelay(x, 4, ring, 1, pos, 1, .5f));
        SIGNAL(x, 1, 2, 1.5, .75, 7);
        SIGNAL(ring, .375);
        REQUIRE(pos == 0);
        return true;
    });
    test("Нулевой wet не останавливает историю", [] {
        float x[] = {-1, .25f}, y[2] = {}, ring[2] = {};
        size_t pos = 0;
        REQUIRE(processDelay(x, 2, ring, 2, pos, 0, 0));
        SIGNAL(x, -1, .25);
        REQUIRE(processDelay(y, 2, ring, 2, pos, 1, 0));
        SIGNAL(y, -1, .25);
        return true;
    });
    test("Начальная позиция, разные wet и feedback", [] {
        float x[] = {1, -.5f}, ring[] = {1, 0, -.5f};
        size_t pos = 2;
        REQUIRE(processDelay(x, 2, ring, 3, pos, .25f, .5f));
        SIGNAL(x, .875, -.25);
        SIGNAL(ring, 0, 0, .75);
        REQUIRE(pos == 1);
        REQUIRE(processDelay(nullptr, 0, ring, 3, pos, 1, .9f));
        SIGNAL(ring, 0, 0, .75);
        REQUIRE(pos == 1);
        return true;
    });
    test("Разбиение на блоки и независимый расчёт без кольца", [] {
        constexpr size_t n = 509, delay = 13;
        float x[n], y[n], history[n], ring[delay] = {}, second[delay] = {};
        size_t pos = 0, other = 0;
        for (size_t i = 0; i < n; ++i)
            x[i] = y[i] = float(int(i % 11) - 5) / 8;
        RT(REQUIRE(processDelay(x, n, ring, delay, pos, .4f, .7f)));
        for (size_t i = 0; i < n;)
        {
            const size_t count = std::min(n - i, 1 + (i * 3) % 29);
            RT(REQUIRE(processDelay(y + i, count, second, delay, other, .4f, .7f)));
            i += count;
        }
        for (size_t i = 0; i < n; ++i)
        {
            const float input = float(int(i % 11) - 5) / 8;
            const float echo = i < delay ? 0 : history[i - delay];
            history[i] = input + .7f * echo;
            NEAR(x[i], input + .4f * echo);
            NEAR(y[i], x[i]);
        }
        REQUIRE(pos == n % delay && other == pos);
        for (size_t i = 0; i < delay; ++i)
            NEAR(ring[i], second[i]);
        return true;
    });
    test("Ошибка сохраняет звук, кольцо и позицию", [] {
        float x[] = {1, 2}, ring[] = {.5f, -.25f};
        size_t pos = 1;
        for (float v : {-.1f, 1.1f, NAN, INFINITY})
        {
            REQUIRE(!processDelay(x, 2, ring, 2, pos, v, 0));
            REQUIRE(!processDelay(x, 2, ring, 2, pos, 1, v));
        }
        REQUIRE(!processDelay(x, 2, ring, 2, pos, 0, 1));
        REQUIRE(!processDelay(nullptr, 0, ring, 2, pos, NAN, 0));
        REQUIRE(!processDelay(nullptr, 2, ring, 2, pos, 1, 0));
        REQUIRE(!processDelay(x, 2, nullptr, 2, pos, 1, 0));
        REQUIRE(!processDelay(x, 2, ring, 0, pos, 1, 0));
        REQUIRE(pos == 1);
        pos = 2;
        REQUIRE(!processDelay(x, 2, ring, 2, pos, 1, 0));
        REQUIRE(pos == 2);
        SIGNAL(x, 1, 2);
        SIGNAL(ring, .5, -.25);
        return true;
    });
    return summary();
}
