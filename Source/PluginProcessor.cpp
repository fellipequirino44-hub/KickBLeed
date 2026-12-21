#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

using Range = juce::NormalisableRange<float>;

juce::AudioProcessorValueTreeState::ParameterLayout KickBleedAudioProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "hpf", 1 }, "Filtro HPF (Hz)",
        Range (80.0f, 1000.0f, 1.0f, 0.4f), 300.0f));

    layout.add (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "slope", 1 }, "Inclinacao do filtro",
        juce::StringArray { "6 dB/oit", "12 dB/oit" }, 0));

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "thr", 1 }, "Threshold (dB)",
        Range (-60.0f, 0.0f, 0.1f), -18.0f));

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "atk", 1 }, "Ataque (ms)",
        Range (0.01f, 5.0f, 0.01f, 0.4f), 0.05f));

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "rel", 1 }, "Release (ms)",
        Range (1.0f, 300.0f, 0.1f, 0.5f), 40.0f));

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "amount", 1 }, "Quantidade (%)",
        Range (0.0f, 100.0f, 0.1f), 100.0f));

    layout.add (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "listen", 1 }, "Ouvir o que e cancelado", false));

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "out", 1 }, "Saida (dB)",
        Range (-12.0f, 12.0f, 0.1f), 0.0f));

    return layout;
}

KickBleedAudioProcessor::KickBleedAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
    hpfParam    = apvts.getRawParameterValue ("hpf");
    slopeParam  = apvts.getRawParameterValue ("slope");
    thrParam    = apvts.getRawParameterValue ("thr");
    atkParam    = apvts.getRawParameterValue ("atk");
    relParam    = apvts.getRawParameterValue ("rel");
    amountParam = apvts.getRawParameterValue ("amount");
    listenParam = apvts.getRawParameterValue ("listen");
    outParam    = apvts.getRawParameterValue ("out");
}

bool KickBleedAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& in  = layouts.getMainInputChannelSet();
    const auto& out = layouts.getMainOutputChannelSet();

    if (in != out)
        return false;

    return in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo();
}

void KickBleedAudioProcessor::prepareToPlay (double newSampleRate, int)
{
    sampleRate = newSampleRate;

    for (auto& c : channels)
        c = ChannelState();

    amountSmoothed.reset (sampleRate, 0.02);
    outputSmoothed.reset (sampleRate, 0.02);
    amountSmoothed.setCurrentAndTargetValue (amountParam->load() * 0.01f);
    outputSmoothed.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (outParam->load()));

    meterInDb.store (-60.0f, std::memory_order_relaxed);
    meterCancelledDb.store (-60.0f, std::memory_order_relaxed);
    meterGrDb.store (0.0f, std::memory_order_relaxed);
    meterHpfDb.store (-60.0f, std::memory_order_relaxed);
}

void KickBleedAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numCh = juce::jmin (buffer.getNumChannels(), 2);
    const int numSamples = buffer.getNumSamples();

    for (int ch = numCh; ch < buffer.getNumChannels(); ++ch)
        buffer.clear (ch, 0, numSamples);

    const float sr = (float) sampleRate;

    const float fc = juce::jmin (hpfParam->load(), sr * 0.45f);
    const float k  = std::tan (juce::MathConstants<float>::pi * fc / sr);
    const float b0 = 1.0f / (1.0f + k);
    const float a1 = (1.0f - k) / (1.0f + k);
    const int stages = slopeParam->load() > 0.5f ? 2 : 1;

    const float thr = juce::Decibels::decibelsToGain (thrParam->load());
    const float atkCoef = std::exp (-1.0f / (juce::jmax (0.005f, atkParam->load()) * 0.001f * sr));
    const float relCoef = std::exp (-1.0f / (juce::jmax (0.5f,   relParam->load()) * 0.001f * sr));

    const bool listen = listenParam->load() > 0.5f;

    amountSmoothed.setTargetValue (amountParam->load() * 0.01f);
    outputSmoothed.setTargetValue (juce::Decibels::decibelsToGain (outParam->load()));

    float blockMaxIn   = 0.0f;
    float blockMaxHpf  = 0.0f;
    float blockMaxCanc = 0.0f;
    float blockMinGain = 1.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        const float amount = amountSmoothed.getNextValue();
        const float outGain = outputSmoothed.getNextValue();

        for (int ch = 0; ch < numCh; ++ch)
        {
            auto& st = channels[(size_t) ch];
            float* data = buffer.getWritePointer (ch);
            const float x = data[i];

            const float absX = std::abs (x);
            if (absX > blockMaxIn)
                blockMaxIn = absX;

            float s = x;
            for (int stage = 0; stage < stages; ++stage)
            {
                const float y = b0 * (s - st.x1[stage]) + a1 * st.y1[stage];
                st.x1[stage] = s;
                st.y1[stage] = y;
                s = y;
            }

            const float mag = std::abs (s);
            if (mag > blockMaxHpf)
                blockMaxHpf = mag;

            const float target = mag > thr ? thr / mag : 1.0f;
            const float coef = target < st.gain ? atkCoef : relCoef;
            st.gain = target + coef * (st.gain - target);

            if (st.gain < blockMinGain)
                blockMinGain = st.gain;

            const float limited = s * st.gain;

            const float cancelled = amount * limited;
            const float absCanc = std::abs (cancelled);
            if (absCanc > blockMaxCanc)
                blockMaxCanc = absCanc;

            const float result = listen ? cancelled : (x - cancelled);

            data[i] = result * outGain;
        }
    }

    meterInDb.store        (juce::Decibels::gainToDecibels (blockMaxIn,   -60.0f), std::memory_order_relaxed);
    meterHpfDb.store       (juce::Decibels::gainToDecibels (blockMaxHpf,  -60.0f), std::memory_order_relaxed);
    meterCancelledDb.store (juce::Decibels::gainToDecibels (blockMaxCanc, -60.0f), std::memory_order_relaxed);
    meterGrDb.store        (juce::Decibels::gainToDecibels (blockMinGain, -60.0f), std::memory_order_relaxed);
}

juce::AudioProcessorEditor* KickBleedAudioProcessor::createEditor()
{
    return new KickBleedAudioProcessorEditor (*this);
}

void KickBleedAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void KickBleedAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new KickBleedAudioProcessor();
}
