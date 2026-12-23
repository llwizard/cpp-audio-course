#include "AudioFormat.h"
#include "../../include/check.h"
int main()
{
    test("Один канал и полмиллисекунды",
         []()
         {
             const AudioFormat f;
             size_t n = 10;
             REQUIRE(f.rate() == 48000 && f.channels() == 1);
             REQUIRE(f.framesFor(24, n) && n == 24);
             REQUIRE(f.bytesFor(n, n) && n == 48);
             CLOSE(f.seconds(24), .0005, 1e-12);
             NEAR(f.nyquistHz(), 24000);
             return true;
         });
    test("Пять секунд стерео",
         []()
         {
             AudioFormat f;
             size_t frames = 0, bytes = 0;
             REQUIRE(f.configure(48000, 2));
             REQUIRE(f.framesFor(480000, frames) && frames == 240000);
             NEAR(f.seconds(frames), 5);
             REQUIRE(f.bytesFor(frames, bytes) && bytes == 960000);
             return true;
         });
    test("Оборванная пара и нулевой блок",
         []()
         {
             AudioFormat f;
             size_t n = 19;
             REQUIRE(f.configure(44100, 2));
             REQUIRE(!f.framesFor(3, n) && n == 19);
             REQUIRE(f.framesFor(0, n) && n == 0);
             REQUIRE(f.bytesFor(0, n) && n == 0);
             NEAR(f.seconds(0), 0);
             return true;
         });
    test("Отказ сохраняет оба поля",
         []()
         {
             AudioFormat f;
             REQUIRE(f.configure(8000, 2) && f.configure(192000, 1));
             REQUIRE(!f.configure(7999, 2) && !f.configure(192001, 2) &&
                     !f.configure(48000, 0) && !f.configure(44100, 3));
             REQUIRE(f.rate() == 192000 && f.channels() == 1);
             return true;
         });
    test("Нечётная частота и повторное воспроизведение",
         []()
         {
             AudioFormat f;
             REQUIRE(f.configure(44101, 1));
             NEAR(f.nyquistHz(), 22050.5);
             REQUIRE(f.configure(96000, 1));
             NEAR(f.seconds(48000), .5);
             NEAR(f.nyquistHz(), 48000);
             return true;
         });
    test("Последний представимый размер",
         []()
         {
             AudioFormat f;
             for (unsigned c : {1, 2})
             {
                 REQUIRE(f.configure(44100, c));
                 size_t b = 0, n = SIZE_MAX / (2 * c);
                 REQUIRE(f.bytesFor(n, b) && b == n * 2 * c);
                 const size_t old = b;
                 REQUIRE(!f.bytesFor(n + 1, b) && !f.bytesFor(SIZE_MAX, b) && b == old);
             }
             return true;
         });
    return summary();
}
