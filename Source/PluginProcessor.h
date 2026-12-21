#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <array>
#include <atomic>

class KickBleedAudioProcessor : public juce::AudioProcessor
{
public:
    KickBleedAudioProcessor();
    ~KickBleedAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "KickBleed"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

    std::atomic<float> meterInDb        { -60.0f };
    std::atomic<float> meterCancelledDb { -60.0f };
    std::atomic<float> meterGrDb        { 0.0f };
    std::atomic<float> meterHpfDb       { -60.0f };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    struct ChannelState
    {
        float x1[2] { 0.0f, 0.0f };
        float y1[2] { 0.0f, 0.0f };
        float gain = 1.0f;
    };

    std::array<ChannelState, 2> channels;
    double sampleRate = 44100.0;

    juce::SmoothedValue<float> amountSmoothed, outputSmoothed;

    std::atomic<float>* hpfParam    = nullptr;
    std::atomic<float>* slopeParam  = nullptr;
    std::atomic<float>* thrParam    = nullptr;
    std::atomic<float>* atkParam    = nullptr;
    std::atomic<float>* relParam    = nullptr;
    std::atomic<float>* amountParam = nullptr;
    std::atomic<float>* listenParam = nullptr;
    std::atomic<float>* outParam    = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KickBleedAudioProcessor)
};
