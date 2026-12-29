#include "Peaks.h"
#include "../../include/check.h"

int main()
{
    test("Знак, равенство порогу и плоская вершина", [] {
        float x[] = {0, -.8f, 0, .6f, .6f, 0, .5f, 0};
        size_t ids[] = {77, 77, 77};
        RT(REQUIRE(findPeaks(x, 8, .5f, ids, 3) == 2));
        REQUIRE(ids[0] == 1 && ids[1] == 6 && ids[2] == 77);
        SIGNAL(x, 0, -.8, 0, .6, .6, 0, .5, 0);
        return true;
    });
    test("Соседи сравниваются по модулю", [] {
        float x[] = {-1, .9f, -.3f, .4f, -.7f, -.1f, 1};
        size_t id = 0;
        REQUIRE(findPeaks(x, 7, 0, &id, 1) == 1 && id == 4);
        return true;
    });
    test("Подсчёт без записи и короткий выход", [] {
        float x[] = {0, 1, 0, -1, 0, 1, 0};
        size_t ids[] = {9, 9};
        REQUIRE(findPeaks(x, 7, 1, nullptr, 0) == 3);
        REQUIRE(findPeaks(x, 7, 1, ids, 1) == 3);
        REQUIRE(ids[0] == 1 && ids[1] == 9);
        return true;
    });
    test("Пустота, края, тишина", [] {
        float x[] = {0, 1, 0}, quiet[8] = {};
        size_t id = 9;
        for (size_t n = 0; n < 3; ++n)
            REQUIRE(findPeaks(x, n, 0, &id, 1) == 0);
        REQUIRE(findPeaks(quiet, 8, 0, &id, 1) == 0);
        REQUIRE(id == 9);
        REQUIRE(findPeaks(x, 3, 0, &id, 1) == 1 && id == 1);
        return true;
    });
    test("Ошибки не меняют выход", [] {
        float x[] = {0, 1, 0};
        size_t id = 91;
        for (float t : {-1.f, NAN, INFINITY})
            REQUIRE(findPeaks(x, 3, t, &id, 1) == 0);
        REQUIRE(findPeaks(nullptr, 3, 0, &id, 1) == 0);
        REQUIRE(findPeaks(x, 3, 0, nullptr, 1) == 0);
        REQUIRE(id == 91);
        return true;
    });
    test("Порядок 512 пиков", [] {
        float x[1025] = {};
        size_t ids[512] = {};
        for (size_t i = 1; i < 1025; i += 2)
            x[i] = i % 4 == 1 ? -.75f : .8f;
        RT(REQUIRE(findPeaks(x, 1025, .7f, ids, 512) == 512));
        for (size_t i = 0; i < 512; ++i)
            REQUIRE(ids[i] == 2 * i + 1);
        return true;
    });
    return summary();
}
