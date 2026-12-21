#include "PluginEditor.h"
#include <algorithm>
#include <cmath>

//==============================================================================
// SunshineLookAndFeel
//==============================================================================
SunshineLookAndFeel::SunshineLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, textMain());
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xFF0E1014));
    setColour (juce::Slider::textBoxOutlineColourId, panelBorder());
    setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xFF0E1014));
    setColour (juce::ComboBox::textColourId, textMain());
    setColour (juce::ComboBox::outlineColourId, panelBorder());
    setColour (juce::PopupMenu::backgroundColourId, panelDark());
    setColour (juce::PopupMenu::textColourId, textMain());
    setColour (juce::PopupMenu::highlightedBackgroundColourId, goldPrimary().withAlpha (0.25f));
}

void SunshineLookAndFeel::drawRotarySlider (juce::Graphics& g,
                                             int x, int y, int width, int height,
                                             float sliderPosProportional,
                                             float rotaryStartAngle,
                                             float rotaryEndAngle,
                                             juce::Slider& slider)
{
    const auto bounds = juce::Rectangle<float> (static_cast<float> (x),
                                                static_cast<float> (y),
                                                static_cast<float> (width),
                                                static_cast<float> (height)).reduced (6.0f);

    const float radius  = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const float centreX = bounds.getCentreX();
    const float centreY = bounds.getCentreY();
    const float angle   = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    juce::Path bgArc;
    bgArc.addCentredArc (centreX, centreY, radius, radius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour (juce::Colour (0xFF1E2128));
    g.strokePath (bgArc, juce::PathStrokeType (3.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const juce::Colour activeColour = slider.findColour (juce::Slider::rotarySliderFillColourId);
    if (sliderPosProportional > 0.0f)
    {
        juce::Path valueArc;
        valueArc.addCentredArc (centreX, centreY, radius, radius, 0.0f, rotaryStartAngle, angle, true);
        g.setColour (activeColour);
        g.strokePath (valueArc, juce::PathStrokeType (3.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    const float knobRadius = radius * 0.74f;
    juce::Rectangle<float> knobRect (centreX - knobRadius, centreY - knobRadius, knobRadius * 2.0f, knobRadius * 2.0f);

    juce::ColourGradient grad (juce::Colour (0xFF2F343F), centreX, centreY - knobRadius,
                               juce::Colour (0xFF14161C), centreX, centreY + knobRadius, false);
    g.setGradientFill (grad);
    g.fillEllipse (knobRect);

    g.setColour (juce::Colour (0xFF07080A));
    g.drawEllipse (knobRect, 1.2f);

    juce::Path pointer;
    const float pointerLength    = knobRadius * 0.62f;
    const float pointerThickness = 2.4f;
    pointer.addRoundedRectangle (-pointerThickness * 0.5f, -knobRadius + 3.0f,
                                 pointerThickness, pointerLength, 1.2f);
    pointer.applyTransform (juce::AffineTransform::rotation (angle).translated (centreX, centreY));

    g.setColour (activeColour);
    g.fillPath (pointer);
}

void SunshineLookAndFeel::drawLinearSlider (juce::Graphics& g,
                                             int x, int y, int width, int height,
                                             float sliderPos,
                                             float /*minSliderPos*/,
                                             float /*maxSliderPos*/,
                                             const juce::Slider::SliderStyle style,
                                             juce::Slider& slider)
{
    if (style != juce::Slider::LinearVertical)
    {
        LookAndFeel_V4::drawLinearSlider (g, x, y, width, height, sliderPos, 0.0f, 0.0f, style, slider);
        return;
    }

    const float trackW = 6.0f;
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float top = static_cast<float> (y);
    const float bottom = static_cast<float> (y + height);

    juce::Rectangle<float> trackRect (cx - trackW * 0.5f, top, trackW, static_cast<float> (height));
    g.setColour (juce::Colour (0xFF07080A));
    g.fillRoundedRectangle (trackRect, 3.0f);

    g.setColour (panelBorder());
    g.drawRoundedRectangle (trackRect, 3.0f, 1.0f);

    juce::Rectangle<float> fillRect (cx - trackW * 0.5f, sliderPos, trackW, std::max (0.0f, bottom - sliderPos));
    g.setColour (goldPrimary().withAlpha (0.85f));
    g.fillRoundedRectangle (fillRect, 3.0f);

    const float thumbW = static_cast<float> (width) * 0.72f;
    const float thumbH = 16.0f;
    juce::Rectangle<float> thumb (cx - thumbW * 0.5f, sliderPos - thumbH * 0.5f, thumbW, thumbH);

    juce::ColourGradient thumbGrad (juce::Colour (0xFF4A412A), thumb.getX(), thumb.getY(),
                                    juce::Colour (0xFF1F1B12), thumb.getX(), thumb.getBottom(), false);
    g.setGradientFill (thumbGrad);
    g.fillRoundedRectangle (thumb, 3.0f);

    g.setColour (goldPrimary());
    g.drawHorizontalLine (static_cast<int> (thumb.getCentreY()), thumb.getX() + 4.0f, thumb.getRight() - 4.0f);
    g.setColour (juce::Colour (0xFF07080A));
    g.drawRoundedRectangle (thumb, 3.0f, 1.2f);
}

void SunshineLookAndFeel::drawComboBox (juce::Graphics& g,
                                         int width, int height,
                                         bool /*isButtonDown*/,
                                         int /*buttonX*/, int /*buttonY*/, int /*buttonW*/, int /*buttonH*/,
                                         juce::ComboBox& box)
{
    auto bounds = juce::Rectangle<float> (0.0f, 0.0f, static_cast<float> (width), static_cast<float> (height));
    g.setColour (box.findColour (juce::ComboBox::backgroundColourId));
    g.fillRoundedRectangle (bounds, 5.0f);

    g.setColour (box.findColour (juce::ComboBox::outlineColourId));
    g.drawRoundedRectangle (bounds.reduced (0.5f), 5.0f, 1.0f);

    juce::Path arrow;
    const float arrowX = static_cast<float> (width) - 18.0f;
    const float arrowY = static_cast<float> (height) * 0.5f - 2.0f;
    arrow.addTriangle (arrowX, arrowY, arrowX + 9.0f, arrowY, arrowX + 4.5f, arrowY + 5.0f);
    g.setColour (goldPrimary());
    g.fillPath (arrow);
}

void SunshineLookAndFeel::drawToggleButton (juce::Graphics& g,
                                             juce::ToggleButton& button,
                                             bool shouldDrawButtonAsHighlighted,
                                             bool /*shouldDrawButtonAsDown*/)
{
    const auto bounds = button.getLocalBounds().toFloat().reduced (1.0f);
    const bool isOn = button.getToggleState();

    juce::Colour bg = isOn ? goldPrimary() : juce::Colour (0xFF1A1D24);
    if (shouldDrawButtonAsHighlighted && ! isOn)
        bg = bg.brighter (0.12f);

    g.setColour (bg);
    g.fillRoundedRectangle (bounds, 6.0f);

    g.setColour (isOn ? goldLight() : panelBorder());
    g.drawRoundedRectangle (bounds, 6.0f, 1.2f);

    g.setColour (isOn ? juce::Colour (0xFF0B0C0E) : textMain());
    g.setFont (juce::Font (juce::FontOptions (12.0f).withStyle ("Bold")));
    g.drawText (button.getButtonText(), bounds, juce::Justification::centred, false);
}

//==============================================================================
// SignalDisplayComponent
//==============================================================================
SignalDisplayComponent::SignalDisplayComponent()
{
    hpfHistory.fill (-60.0f);
}

void SignalDisplayComponent::pushSample (float hpfDb, float thresholdDb)
{
    hpfHistory[static_cast<size_t> (writeIndex)] = juce::jlimit (-60.0f, 0.0f, hpfDb);
    writeIndex = (writeIndex + 1) % historySize;
    currentThresholdDb = juce::jlimit (-60.0f, 0.0f, thresholdDb);
    repaint();
}

void SignalDisplayComponent::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();

    g.setColour (juce::Colour (0xFF07080A));
    g.fillRoundedRectangle (bounds, 6.0f);

    const std::array<float, 5> dbLines { 0.0f, -12.0f, -24.0f, -36.0f, -48.0f };
    g.setFont (juce::Font (juce::FontOptions (10.0f)));

    for (float db : dbLines)
    {
        const float y = juce::jmap (db, -60.0f, 0.0f, bounds.getBottom() - 8.0f, bounds.getY() + 8.0f);
        g.setColour (juce::Colour (0xFF15181E));
        g.drawHorizontalLine (static_cast<int> (y), bounds.getX() + 4.0f, bounds.getRight() - 4.0f);

        g.setColour (SunshineLookAndFeel::textMuted().withAlpha (0.6f));
        g.drawText (juce::String (static_cast<int> (db)) + " dB",
                    static_cast<int> (bounds.getX() + 8.0f),
                    static_cast<int> (y - 12.0f),
                    44, 12,
                    juce::Justification::left);
    }

    juce::Path signalPath;
    juce::Path strokePath;

    const float plotLeft   = bounds.getX() + 4.0f;
    const float plotRight  = bounds.getRight() - 4.0f;
    const float plotTop    = bounds.getY() + 8.0f;
    const float plotBottom = bounds.getBottom() - 8.0f;
    const float plotW      = plotRight - plotLeft;

    signalPath.startNewSubPath (plotLeft, plotBottom);

    for (int i = 0; i < historySize; ++i)
    {
        const int idx = (writeIndex + i) % historySize;
        const float x = plotLeft + (static_cast<float> (i) / static_cast<float> (historySize - 1)) * plotW;
        const float y = juce::jmap (hpfHistory[static_cast<size_t> (idx)], -60.0f, 0.0f, plotBottom, plotTop);

        signalPath.lineTo (x, y);
        if (i == 0)
            strokePath.startNewSubPath (x, y);
        else
            strokePath.lineTo (x, y);
    }

    signalPath.lineTo (plotRight, plotBottom);
    signalPath.closeSubPath();

    juce::ColourGradient areaGrad (SunshineLookAndFeel::goldPrimary().withAlpha (0.24f), plotLeft, plotTop,
                                   SunshineLookAndFeel::goldPrimary().withAlpha (0.02f), plotLeft, plotBottom, false);
    g.setGradientFill (areaGrad);
    g.fillPath (signalPath);

    g.setColour (SunshineLookAndFeel::goldLight());
    g.strokePath (strokePath, juce::PathStrokeType (1.6f));

    const float thrY = juce::jmap (currentThresholdDb, -60.0f, 0.0f, plotBottom, plotTop);
    const float dashLengths[2] = { 6.0f, 4.0f };
    g.setColour (SunshineLookAndFeel::goldPrimary());
    g.drawDashedLine (juce::Line<float> (plotLeft, thrY, plotRight, thrY), dashLengths, 2, 1.8f);

    g.setFont (juce::Font (juce::FontOptions (11.0f).withStyle ("Bold")));
    g.drawText ("THR " + juce::String (currentThresholdDb, 1) + " dB",
                static_cast<int> (plotRight - 96.0f),
                static_cast<int> (thrY - 15.0f),
                92, 14,
                juce::Justification::right);

    g.setColour (SunshineLookAndFeel::panelBorder());
    g.drawRoundedRectangle (bounds.reduced (0.5f), 6.0f, 1.2f);
}

//==============================================================================
// KickBleedAudioProcessorEditor
//==============================================================================
KickBleedAudioProcessorEditor::KickBleedAudioProcessorEditor (KickBleedAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lookAndFeel);

    addAndMakeVisible (signalDisplay);

    configureKnob (hpfSlider,    hpfLabel,    "HPF");
    configureKnob (atkSlider,    atkLabel,    "ATAQUE");
    configureKnob (relSlider,    relLabel,    "RELEASE");
    configureKnob (amountSlider, amountLabel, "QUANTIDADE");
    configureKnob (outSlider,    outLabel,    "SAIDA");

    hpfSlider.setColour    (juce::Slider::rotarySliderFillColourId, SunshineLookAndFeel::goldPrimary());
    atkSlider.setColour    (juce::Slider::rotarySliderFillColourId, SunshineLookAndFeel::goldPrimary());
    relSlider.setColour    (juce::Slider::rotarySliderFillColourId, SunshineLookAndFeel::goldPrimary());
    amountSlider.setColour (juce::Slider::rotarySliderFillColourId, SunshineLookAndFeel::goldPrimary());
    outSlider.setColour    (juce::Slider::rotarySliderFillColourId, SunshineLookAndFeel::textMain());

    hpfSlider.setTextValueSuffix    (" Hz");
    atkSlider.setTextValueSuffix    (" ms");
    relSlider.setTextValueSuffix    (" ms");
    amountSlider.setTextValueSuffix (" %");
    outSlider.setTextValueSuffix    (" dB");

    thrSlider.setSliderStyle (juce::Slider::LinearVertical);
    thrSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 20);
    thrSlider.setTextValueSuffix (" dB");
    addAndMakeVisible (thrSlider);

    thrLabel.setText ("THRESHOLD", juce::dontSendNotification);
    thrLabel.setJustificationType (juce::Justification::centred);
    thrLabel.setColour (juce::Label::textColourId, SunshineLookAndFeel::goldPrimary());
    thrLabel.setFont (juce::Font (juce::FontOptions (11.5f).withStyle ("Bold")));
    addAndMakeVisible (thrLabel);

    slopeBox.addItem ("6 dB/oit", 1);
    slopeBox.addItem ("12 dB/oit", 2);
    slopeBox.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (slopeBox);

    slopeLabel.setText ("INCLINACAO", juce::dontSendNotification);
    slopeLabel.setJustificationType (juce::Justification::centred);
    slopeLabel.setColour (juce::Label::textColourId, SunshineLookAndFeel::textMuted());
    slopeLabel.setFont (juce::Font (juce::FontOptions (10.5f).withStyle ("Bold")));
    addAndMakeVisible (slopeLabel);

    addAndMakeVisible (listenButton);

    hpfAttachment    = std::make_unique<SliderAttachment>   (audioProcessor.apvts, "hpf",    hpfSlider);
    thrAttachment    = std::make_unique<SliderAttachment>   (audioProcessor.apvts, "thr",    thrSlider);
    atkAttachment    = std::make_unique<SliderAttachment>   (audioProcessor.apvts, "atk",    atkSlider);
    relAttachment    = std::make_unique<SliderAttachment>   (audioProcessor.apvts, "rel",    relSlider);
    amountAttachment = std::make_unique<SliderAttachment>   (audioProcessor.apvts, "amount", amountSlider);
    outAttachment    = std::make_unique<SliderAttachment>   (audioProcessor.apvts, "out",    outSlider);
    slopeAttachment  = std::make_unique<ComboBoxAttachment> (audioProcessor.apvts, "slope",  slopeBox);
    listenAttachment = std::make_unique<ButtonAttachment>   (audioProcessor.apvts, "listen", listenButton);

    setResizable (true, true);
    setResizeLimits (680, 425, 1360, 850);
    getConstrainer()->setFixedAspectRatio (800.0 / 500.0);
    setSize (800, 500);

    startTimerHz (60);
}

KickBleedAudioProcessorEditor::~KickBleedAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void KickBleedAudioProcessorEditor::configureKnob (juce::Slider& slider,
                                                   juce::Label& label,
                                                   const juce::String& name)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 72, 20);
    addAndMakeVisible (slider);

    label.setText (name, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setColour (juce::Label::textColourId, SunshineLookAndFeel::textMuted());
    label.setFont (juce::Font (juce::FontOptions (10.5f).withStyle ("Bold")));
    addAndMakeVisible (label);
}

void KickBleedAudioProcessorEditor::timerCallback()
{
    const float targetIn   = audioProcessor.meterInDb.load (std::memory_order_relaxed);
    const float targetCanc = audioProcessor.meterCancelledDb.load (std::memory_order_relaxed);
    const float targetGr   = audioProcessor.meterGrDb.load (std::memory_order_relaxed);
    const float targetHpf  = audioProcessor.meterHpfDb.load (std::memory_order_relaxed);
    const float thrDb      = static_cast<float> (thrSlider.getValue());

    const float coeff = 0.25f;
    smoothInDb   += (targetIn   - smoothInDb)   * coeff;
    smoothCancDb += (targetCanc - smoothCancDb) * coeff;
    smoothGrDb   += (targetGr   - smoothGrDb)   * coeff;
    smoothHpfDb  += (targetHpf  - smoothHpfDb)  * coeff;

    signalDisplay.pushSample (smoothHpfDb, thrDb);

    repaint (inMeterBounds.getSmallestIntegerContainer());
    repaint (cancMeterBounds.getSmallestIntegerContainer());
    repaint (grMeterBounds.getSmallestIntegerContainer());
}

void KickBleedAudioProcessorEditor::drawLogo (juce::Graphics& g, juce::Rectangle<float> bounds)
{
    const float cx = bounds.getCentreX();
    const float cy = bounds.getCentreY();
    const float radius = bounds.getHeight() * 0.42f;

    g.setColour (SunshineLookAndFeel::goldPrimary());

    g.drawEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.8f);

    const float lineLen = radius * 0.45f;
    g.drawLine (cx - radius - lineLen, cy, cx - radius + radius * 0.15f, cy, 1.8f);
    g.drawLine (cx + radius - radius * 0.15f, cy, cx + radius + lineLen, cy, 1.8f);

    juce::Path playTriangle;
    const float triW = radius * 0.58f;
    const float triH = radius * 0.65f;
    playTriangle.addTriangle (cx - triW * 0.35f, cy - triH * 0.5f,
                              cx - triW * 0.35f, cy + triH * 0.5f,
                              cx + triW * 0.65f, cy);
    g.strokePath (playTriangle, juce::PathStrokeType (1.8f, juce::PathStrokeType::miterJoin, juce::PathStrokeType::rounded));
}

void KickBleedAudioProcessorEditor::drawVerticalMeter (juce::Graphics& g,
                                                       juce::Rectangle<float> bounds,
                                                       float dbValue,
                                                       float minDb,
                                                       float maxDb,
                                                       juce::Colour lowColour,
                                                       juce::Colour highColour,
                                                       bool invertFromTop,
                                                       const juce::String& labelText)
{
    auto labelArea = bounds.removeFromBottom (18.0f);
    auto barArea   = bounds.reduced (4.0f, 0.0f);

    g.setColour (juce::Colour (0xFF07080A));
    g.fillRoundedRectangle (barArea, 4.0f);

    const float norm = juce::jlimit (0.0f, 1.0f, juce::jmap (dbValue, minDb, maxDb, 0.0f, 1.0f));

    juce::Rectangle<float> fillRect;
    if (invertFromTop)
    {
        const float grNorm = 1.0f - norm;
        fillRect = barArea.withHeight (barArea.getHeight() * grNorm);
    }
    else
    {
        const float h = barArea.getHeight() * norm;
        fillRect = barArea.withY (barArea.getBottom() - h).withHeight (h);
    }

    juce::ColourGradient grad (highColour, barArea.getX(), barArea.getY(),
                               lowColour,  barArea.getX(), barArea.getBottom(), false);
    g.setGradientFill (grad);
    g.fillRoundedRectangle (fillRect, 3.0f);

    g.setColour (SunshineLookAndFeel::panelBorder());
    g.drawRoundedRectangle (barArea, 4.0f, 1.0f);

    g.setColour (SunshineLookAndFeel::textMuted());
    g.setFont (juce::Font (juce::FontOptions (10.0f).withStyle ("Bold")));
    g.drawText (labelText, labelArea, juce::Justification::centred, false);
}

void KickBleedAudioProcessorEditor::paint (juce::Graphics& g)
{
    juce::ColourGradient bgGrad (juce::Colour (0xFF121419), 0.0f, 0.0f,
                                 SunshineLookAndFeel::bgDark(), 0.0f, static_cast<float> (getHeight()), false);
    g.setGradientFill (bgGrad);
    g.fillAll();

    const auto headerArea = getLocalBounds().removeFromTop (54).toFloat();
    g.setColour (juce::Colour (0xFF0E1014));
    g.fillRect (headerArea);
    g.setColour (SunshineLookAndFeel::panelBorder());
    g.drawHorizontalLine (static_cast<int> (headerArea.getBottom()), 0.0f, static_cast<float> (getWidth()));

    drawLogo (g, juce::Rectangle<float> (18.0f, 10.0f, 36.0f, 36.0f));

    g.setColour (SunshineLookAndFeel::goldPrimary());
    g.setFont (juce::Font (juce::FontOptions (21.0f).withStyle ("Bold")));
    g.drawText ("KICKBLEED", 62, 10, 180, 24, juce::Justification::left);

    g.setColour (SunshineLookAndFeel::goldLight());
    g.setFont (juce::Font (juce::FontOptions (9.5f).withStyle ("Bold")));
    g.drawText ("SUNSHINE AUDIOVISUAL STUDIO", 62, 31, 260, 13, juce::Justification::left);

    g.setColour (SunshineLookAndFeel::panelDark());
    auto rightPanel = inMeterBounds.getUnion (grMeterBounds).expanded (10.0f, 12.0f);
    g.fillRoundedRectangle (rightPanel, 8.0f);
    g.setColour (SunshineLookAndFeel::panelBorder());
    g.drawRoundedRectangle (rightPanel, 8.0f, 1.0f);

    drawVerticalMeter (g, inMeterBounds,   smoothInDb,   -60.0f, 0.0f,
                       SunshineLookAndFeel::goldDark(),
                       SunshineLookAndFeel::goldLight(),
                       false, "IN");

    drawVerticalMeter (g, cancMeterBounds, smoothCancDb, -60.0f, 0.0f,
                       SunshineLookAndFeel::goldPrimary().darker (0.2f),
                       SunshineLookAndFeel::goldLight(),
                       false, "CANC");

    drawVerticalMeter (g, grMeterBounds,   smoothGrDb,   -24.0f, 0.0f,
                       SunshineLookAndFeel::accentRed(),
                       SunshineLookAndFeel::accentRed().withAlpha (0.3f),
                       true, "GR");
}

void KickBleedAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();

    auto header = area.removeFromTop (54).reduced (20, 11);
    listenButton.setBounds (header.removeFromRight (215));

    area.reduce (18, 16);

    auto rightCol = area.removeFromRight (215);
    area.removeFromRight (16);

    auto meterBlock = rightCol.removeFromRight (120).reduced (4, 6);
    const int meterW = meterBlock.getWidth() / 3;
    inMeterBounds   = meterBlock.removeFromLeft (meterW).toFloat();
    cancMeterBounds = meterBlock.removeFromLeft (meterW).toFloat();
    grMeterBounds   = meterBlock.toFloat();

    thrLabel.setBounds (rightCol.removeFromTop (20));
    thrSlider.setBounds (rightCol.reduced (6, 4));

    auto displayArea = area.removeFromTop (static_cast<int> (area.getHeight() * 0.56f));
    signalDisplay.setBounds (displayArea);

    area.removeFromTop (16);

    auto controlsRow = area;
    const int knobCount = 5;
    const int slopeColW = 92;
    auto slopeArea = controlsRow.removeFromLeft (slopeColW);
    slopeArea = slopeArea.withSizeKeepingCentre (slopeColW, 56);
    slopeLabel.setBounds (slopeArea.removeFromTop (18));
    slopeBox.setBounds (slopeArea.reduced (2, 4));

    controlsRow.removeFromLeft (8);
    const int knobW = controlsRow.getWidth() / knobCount;

    auto placeKnob = [&controlsRow, knobW] (juce::Slider& slider, juce::Label& label)
    {
        auto cell = controlsRow.removeFromLeft (knobW).reduced (4, 0);
        label.setBounds (cell.removeFromTop (18));
        slider.setBounds (cell);
    };

    placeKnob (hpfSlider,    hpfLabel);
    placeKnob (atkSlider,    atkLabel);
    placeKnob (relSlider,    relLabel);
    placeKnob (amountSlider, amountLabel);
    placeKnob (outSlider,    outLabel);
}
