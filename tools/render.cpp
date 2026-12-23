#include "../labs/04.01-Wave/Wave.h"
#include "../labs/06.02-Synth/Synth.h"
#include <cstdio>
#include <fstream>

int main()
{
    constexpr unsigned rate = 48000;
    Synth synth;
    if (!synth.prepare(rate, 480, 7200))
    {
        std::puts("Сначала реализуй Synth (06.02).");
        return 1;
    }
    Clip song{rate, 1, {}};
    auto append = [&](size_t n) {
        size_t pos = song.samples.size();
        song.samples.resize(pos + n);
        synth.render(song.samples.data() + pos, n);
    };
    constexpr int chords[][3] = {{57, 60, 64}, {53, 57, 60}, {55, 59, 62}, {52, 55, 59}};
    for (const auto& chord : chords)
    {
        for (int note : chord)
        {
            if (!synth.noteOn(note, .65f))
                return 1;
            append(rate / 4);
        }
        for (int note : chord)
            synth.noteOff(note);
        append(rate / 4);
    }
    Bytes wav;
    if (!Wave{}.write(song, wav) || wav.size() != 44 + 2 * song.samples.size())
    {
        std::puts("Проверь кодек Wave (04.01).");
        return 1;
    }
    std::ofstream out(".build/chords.wav", std::ios::binary);
    out.write(reinterpret_cast<const char*>(wav.data()), wav.size());
    out.close();
    if (!out)
        return 1;
    std::puts("Готово → .build/chords.wav  ·  4 с, 48 кГц, mono");
}
