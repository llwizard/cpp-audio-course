#include "monitor.h"
#include "../../practice/simd/Simd.h"

static bool experiment()
{
    auto x = probe(440, fs + 3), layer = probe(444, x.size());
    const float gain = .6f;
    for (auto& sample : x) sample *= gain;
    auto reference = x;
    for (size_t i = 0; i < x.size(); ++i)
        reference[i] += layer[i] * gain;
    if (!mix4(x.data(), layer.data(), x.size(), gain)) return false;
    float error = 0;
    for (size_t i = 0; i < x.size(); ++i)
        error = std::max(error, std::abs(x[i] - reference[i]));
    std::printf("Максимальная разница %.9g\n", error);
    append(reference);
    append(x);
    return true;
}
