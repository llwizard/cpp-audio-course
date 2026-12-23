#include <juce_audio_utils/juce_audio_utils.h>
#include "../labs/09.01-PingPong/PingPong.h"

using Tree = juce::AudioProcessorValueTreeState;
class TapeLab final : public juce::AudioProcessor
{
  public:
    TapeLab()
        : AudioProcessor(BusesProperties()
                             .withInput("Input", juce::AudioChannelSet::stereo(), true)
                             .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
          params(*this, nullptr, "TapeLab", layout())
    {
    }

    // 09.02 Параметры, снимок состояния и восстановление
    static Tree::ParameterLayout layout()
    {
        Tree::ParameterLayout out;
        // TODO
        return out;
    }
    void getStateInformation(juce::MemoryBlock& out) override
    {
        // TODO
    }
    void setStateInformation(const void* bytes, int n) override
    {
        // TODO
    }

    // 10.01 Обработка звука
    void prepareToPlay(double rate, int maxBlock) override
    {
        // TODO
    }
    void releaseResources() override
    {
        // TODO
    }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override
    {
        juce::ScopedNoDenormals guard;
        // TODO
    }

    bool isBusesLayoutSupported(const BusesLayout& b) const override
    {
        return b.getMainInputChannelSet() == juce::AudioChannelSet::stereo() &&
               b.getMainOutputChannelSet() == b.getMainInputChannelSet();
    }
    bool hasEditor() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override
    {
        return new juce::GenericAudioProcessorEditor(*this);
    }
    const juce::String getName() const override { return "TapeLab"; }
    double getTailLengthSeconds() const override { return 140; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

  private:
    Tree params;
    // TODO Объяви поля процессора. Учитывай порядок их инициализации.
};
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new TapeLab; }
