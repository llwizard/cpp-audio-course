#include "History.h"
#include "../../include/check.h"

int main()
{
    test("Пустые ячейки не попадают в запись", [] {
        float ring[] = {7, 7, 7, 7}, dst[] = {8, 8, 8};
        History h{ring, 4, 0, 0};
        REQUIRE(copyRecent(h, dst, 3) == 0);
        float x[] = {1, -2};
        RT(remember(h, x, 2));
        REQUIRE(h.used == 2 && h.next == 2);
        REQUIRE(copyRecent(h, dst, 3) == 2);
        SIGNAL(dst, 1, -2, 8);
        SIGNAL(x, 1, -2);
        return true;
    });
    test("Два блока и чтение через край", [] {
        float ring[4] = {}, x[] = {1, 2, 3, 4, 5, 6}, y[4] = {};
        History h{ring, 4, 0, 0};
        remember(h, x, 3);
        remember(h, x + 3, 3);
        REQUIRE(h.used == 4 && h.next == 2);
        RT(REQUIRE(copyRecent(h, y, 3) == 3));
        SIGNAL(y, 4, 5, 6, 0);
        REQUIRE(copyRecent(h, y, 4) == 4);
        SIGNAL(y, 3, 4, 5, 6);
        REQUIRE(h.used == 4 && h.next == 2);
        SIGNAL(ring, 5, 6, 3, 4);
        return true;
    });
    test("Блок длиннее кольца в несколько раз", [] {
        float x[23], ring[3] = {}, y[3] = {};
        for (int i = 0; i < 23; ++i) x[i] = float(i);
        History h{ring, 3, 0, 0};
        RT(remember(h, x, 23));
        REQUIRE(h.next == 2 && h.used == 3);
        REQUIRE(copyRecent(h, y, 3) == 3);
        SIGNAL(y, 20, 21, 22);
        return true;
    });
    test("Размер один и точное заполнение", [] {
        float x[] = {1, 2}, ring[2] = {}, y[2] = {};
        History h{ring, 1, 0, 0};
        remember(h, x, 2);
        REQUIRE(h.used == 1 && h.next == 0);
        REQUIRE(copyRecent(h, y, 2) == 1);
        SIGNAL(y, 2, 0);
        h = {ring, 2, 0, 0};
        remember(h, x, 2);
        REQUIRE(h.used == 2 && h.next == 0);
        REQUIRE(copyRecent(h, y, 1) == 1);
        SIGNAL(y, 2, 0);
        return true;
    });
    test("Пустые запросы и указатели", [] {
        float x = 1, r = 2;
        History h{&r, 1, 0, 1};
        remember(h, nullptr, 1);
        remember(h, &x, 0);
        REQUIRE(copyRecent(h, nullptr, 1) == 0);
        REQUIRE(copyRecent(h, &x, 0) == 0);
        REQUIRE(h.used == 1 && h.next == 0 && r == 2);
        for (History empty : {History{&r, 0, 0, 0}, History{nullptr, 2, 0, 0}})
        {
            remember(empty, &x, 1);
            REQUIRE(copyRecent(empty, &x, 1) == 0);
            REQUIRE(empty.used == 0 && empty.next == 0);
        }
        REQUIRE(r == 2 && x == 1);
        return true;
    });
    test("После каждого шага доступны последние семь", [] {
        float r[7] = {}, y[7] = {};
        History h{r, 7, 0, 0};
        for (size_t i = 1; i < 100; ++i)
        {
            float x = float(i);
            RT(remember(h, &x, 1));
            const size_t k = std::min(i, size_t(7));
            REQUIRE(h.next == i % 7 && h.used == k);
            RT(REQUIRE(copyRecent(h, y, 7) == k));
            for (size_t j = 0; j < k; ++j) NEAR(y[j], i - k + 1 + j);
        }
        return true;
    });
    return summary();
}
