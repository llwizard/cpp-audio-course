#include <juce_audio_utils/juce_audio_utils.h>
#include "../include/check.h"
using Processor = std::unique_ptr<juce::AudioProcessor>;
static auto instance() { return Processor(createPluginFilter()); }
static juce::RangedAudioParameter* find(Processor& p, juce::String id)
{
    for (auto raw : p->getParameters())
        if (auto param = dynamic_cast<juce::RangedAudioParameter*>(raw);
            param && param->paramID == id)
            return param;
    return nullptr;
}
static float readValue(Processor& p, const char* id)
{
    if (auto param = find(p, id))
        return param->convertFrom0to1(param->getValue());
    return NAN;
}
static bool change(Processor& p, const char* id, float v)
{
    if (auto param = find(p, id))
    {
        param->setValueNotifyingHost(param->convertTo0to1(v));
        return true;
    }
    return false;
}
int main(int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI juceLifetime;
    test("Параметры хоста",
         []() -> bool
         {
             auto p = instance();
             REQUIRE(p->getParameters().size() == 3);
             NEAR(readValue(p, "mix"), .5);
             NEAR(readValue(p, "feedback"), .4);
             CLOSE(readValue(p, "time"), 250, .001);
             return true;
         });
    test("Физические границы",
         []() -> bool
         {
             auto p = instance();
             for (auto id : {"time", "mix", "feedback"})
             {
                 auto param = find(p, id);
                 REQUIRE(param);
                 NEAR(param->convertFrom0to1(0), juce::String(id) == "time" ? 1 : 0);
                 NEAR(param->convertFrom0to1(1), juce::String(id) == "time"
                                                     ? 1000
                                                     : (juce::String(id) == "mix" ? 1 : .9));
             }
             return true;
         });
    test("Восстановление в другом экземпляре",
         []() -> bool
         {
             auto a = instance(), b = instance();
             juce::MemoryBlock state;
             REQUIRE(change(a, "time", 343) && change(a, "mix", .7) &&
                     change(a, "feedback", .125));
             a->getStateInformation(state);
             REQUIRE(state.getSize() > 0);
             b->setStateInformation(state.getData(), int(state.getSize()));
             CLOSE(readValue(b, "time"), 343, .001);
             NEAR(readValue(b, "mix"), .7);
             NEAR(readValue(b, "feedback"), .125);
             REQUIRE(change(a, "mix", 0));
             NEAR(readValue(b, "mix"), .7);
             return true;
         });
    test("Мусор и чужой корневой тег",
         []() -> bool
         {
             auto p = instance();
             REQUIRE(change(p, "mix", .37));
             p->setStateInformation("bad", 3);
             juce::MemoryBlock other;
             juce::AudioProcessor::copyXmlToBinary(juce::XmlElement("Other"), other);
             p->setStateInformation(other.getData(), int(other.getSize()));
             NEAR(readValue(p, "mix"), .37);
             return true;
         });
    if (argc > 1 && juce::String(argv[1]) == "09.02")
        return summary();
    test("Стерео 48 кГц, импульс и хвост через 3 блока",
         []() -> bool
         {
             auto p = instance();
             p->prepareToPlay(48000, 64);
             REQUIRE(change(p, "time", 1) && change(p, "feedback", .5));
             juce::MidiBuffer midi;
             int pos = 0;
             for (int n : {17, 0, 49, 32})
             {
                 juce::AudioBuffer<float> b(2, n);
                 b.clear();
                 if (!pos)
                     b.setSample(0, 0, 1);
                 RT(p->processBlock(b, midi));
                 for (int i = 0; i < n; ++i, ++pos)
                 {
                     NEAR(b.getSample(0, i), pos == 0 || pos == 48 ? .5 : 0);
                     NEAR(b.getSample(1, i), pos == 96 ? .25 : 0);
                 }
             }
             p->releaseResources();
             return true;
         });
    test("Правая дорожка и автоматизация",
         []() -> bool
         {
             auto p = instance();
             p->prepareToPlay(44100, 32);
             juce::MidiBuffer midi;
             REQUIRE(change(p, "mix", 1));
             juce::AudioBuffer<float> b(2, 7);
             b.clear();
             std::fill_n(b.getWritePointer(1), 7, 1);
             p->processBlock(b, midi);
             SIGNAL(b.getReadPointer(1), .375, .25, .125, 0, 0, 0, 0);
             NEAR(b.getSample(0, 0), 0);
             return true;
         });
    test("Повторная подготовка и смена Fs",
         []() -> bool
         {
             auto p = instance();
             juce::MidiBuffer midi;
             juce::AudioBuffer<float> b(2, 97);
             REQUIRE(change(p, "time", 1));
             p->prepareToPlay(48000, 97);
             b.clear();
             b.setSample(0, 96, 1);
             p->processBlock(b, midi);
             p->releaseResources();
             p->prepareToPlay(96000, 97);
             b.clear();
             b.setSample(1, 0, 1);
             p->processBlock(b, midi);
             NEAR(b.getSample(0, 48), 0);
             NEAR(b.getSample(1, 96), .5);
             return true;
         });
    test("Release стирает хвост",
         []() -> bool
         {
             auto p = instance();
             juce::MidiBuffer midi;
             juce::AudioBuffer<float> b(2, 48);
             REQUIRE(change(p, "time", 1));
             p->prepareToPlay(48000, 48);
             b.clear();
             b.setSample(0, 0, 1);
             p->processBlock(b, midi);
             p->releaseResources();
             b.clear();
             p->processBlock(b, midi);
             NEAR(b.getSample(0, 0), 0);
             return true;
         });
    return summary();
}
