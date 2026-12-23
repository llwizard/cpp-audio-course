#include "../labs/04.02-Master/Master.h"
#include <cstdio>
#include <fstream>
#include <iterator>

int main(int argc, char** argv)
{
    if (argc != 2)
        return 1;
    std::ifstream input(argv[1], std::ios::binary);
    if (!input)
    {
        std::puts("Не удалось открыть входной файл.");
        return 1;
    }
    Bytes src(std::istreambuf_iterator<char>{input}, {}), result;
    if (input.bad() || !Master{}.run(src, result, -3, 256, 256))
    {
        std::puts("Нужны решения 04.01 и 04.02 и корректный PCM16 WAV.");
        return 1;
    }
    std::ofstream out(".build/master.wav", std::ios::binary);
    out.write(reinterpret_cast<const char*>(result.data()), result.size());
    out.close();
    if (!out)
        return 1;
    std::puts("Готово → .build/master.wav");
}
