#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include <array>

class SunshineLookAndFeel : public juce::LookAndFeel_V4
{
public:
    SunshineLookAndFeel();

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPos,
                           float minSliderPos,
                           float maxSliderPos,
                           const juce::Slider::SliderStyle style,
                           juce::Slider& slider) override;

    void drawComboBox (juce::Graphics& g,
                       int width, int height,
                       bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH,
                       juce::ComboBox& box) override;

    void drawToggleButton (juce::Graphics& g,
                           juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted,
                           bool shouldDrawButtonAsDown) override;

    static juce::Colour goldPrimary() { return juce::Colour (0xFFD4AF37); }
    static juce::Colour goldLight()   { return juce::Colour (0xFFE6C280); }
    static juce::Colour goldDark()    { return juce::Colour (0xFF997A26); }
    static juce::Colour bgDark()      { return juce::Colour (0xFF0B0C0E); }
    static juce::Colour panelDark()   { return juce::Colour (0xFF12141A); }
    static juce::Colour panelBorder() { return juce::Colour (0xFF22252C); }
    static juce::Colour textMain()    { return juce::Colour (0xFFEAF0F6); }
    static juce::Colour textMuted()   { return juce::Colour (0xFF8A93A0); }
    static juce::Colour accentRed()   { return juce::Colour (0xFFFF4D6D); }
};

class SignalDisplayComponent : public juce::Component
{
public:
    SignalDisplayComponent();

    void pushSample (float hpfDb, float thresholdDb);
    void paint (juce::Graphics& g) override;

private:
    static constexpr int historySize = 180;
    std::array<float, historySize> hpfHistory {};
    int writeIndex = 0;
    float currentThresholdDb = -18.0f;
};

class KickBleedAudioProcessorEditor : public juce::AudioProcessorEditor,
                                      private juce::Timer
{
public:
    explicit KickBleedAudioProcessorEditor (KickBleedAudioProcessor&);
    ~KickBleedAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void configureKnob (juce::Slider& slider, juce::Label& label, const juce::String& name);
    void drawVerticalMeter (juce::Graphics& g,
                            juce::Rectangle<float> bounds,
                            float dbValue,
                            float minDb,
                            float maxDb,
                            juce::Colour lowColour,
                            juce::Colour highColour,
                            bool invertFromTop,
                            const juce::String& labelText);
    void drawLogo (juce::Graphics& g, juce::Rectangle<float> bounds);

    KickBleedAudioProcessor& audioProcessor;
    SunshineLookAndFeel lookAndFeel;

    SignalDisplayComponent signalDisplay;

    juce::Slider hpfSlider, atkSlider, relSlider, amountSlider, outSlider;
    juce::Label  hpfLabel,  atkLabel,  relLabel,  amountLabel,  outLabel;

    juce::Slider thrSlider;
    juce::Label  thrLabel;

    juce::ComboBox     slopeBox;
    juce::Label        slopeLabel;
    juce::ToggleButton listenButton { "OUVIR O QUE E CANCELADO" };

    using SliderAttachment   = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment   = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboBoxAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<SliderAttachment>   hpfAttachment;
    std::unique_ptr<SliderAttachment>   thrAttachment;
    std::unique_ptr<SliderAttachment>   atkAttachment;
    std::unique_ptr<SliderAttachment>   relAttachment;
    std::unique_ptr<SliderAttachment>   amountAttachment;
    std::unique_ptr<SliderAttachment>   outAttachment;
    std::unique_ptr<ComboBoxAttachment> slopeAttachment;
    std::unique_ptr<ButtonAttachment>   listenAttachment;

    float smoothInDb   = -60.0f;
    float smoothCancDb = -60.0f;
    float smoothGrDb   = 0.0f;
    float smoothHpfDb  = -60.0f;

    juce::Rectangle<float> inMeterBounds;
    juce::Rectangle<float> cancMeterBounds;
    juce::Rectangle<float> grMeterBounds;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KickBleedAudioProcessorEditor)
};
