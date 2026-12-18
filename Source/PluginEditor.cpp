#include "PluginEditor.h"

namespace
{
    const juce::Colour background  { 0xff101216 };
    const juce::Colour panel       { 0xff1a1d23 };
    const juce::Colour panelLight  { 0xff252a32 };
    const juce::Colour accent      { 0xffd52b35 };
    const juce::Colour muted       { 0xff9299a4 };
    const juce::Colour ivory       { 0xfff2f0eb };
}

RedPianoAudioProcessorEditor::RedPianoAudioProcessorEditor(RedPianoAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(1040, 650);

    brandLabel.setText("RED", juce::dontSendNotification);
    brandLabel.setFont(juce::Font(juce::FontOptions(30.0f, juce::Font::bold)));
    brandLabel.setColour(juce::Label::textColourId, accent);
    addAndMakeVisible(brandLabel);

    instrumentLabel.setText("PIANO", juce::dontSendNotification);
    instrumentLabel.setFont(juce::Font(juce::FontOptions(30.0f, juce::Font::bold)));
    instrumentLabel.setColour(juce::Label::textColourId, ivory);
    addAndMakeVisible(instrumentLabel);

    statusLabel.setText("SAMPLE ENGINE  •  LIBRARY NOT LOADED", juce::dontSendNotification);
    statusLabel.setFont(juce::Font(juce::FontOptions(11.0f)));
    statusLabel.setColour(juce::Label::textColourId, muted);
    addAndMakeVisible(statusLabel);

    auto setupLabel = [this](juce::Label& label, const juce::String& text)
    {
        label.setText(text, juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centred);
        label.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
        label.setColour(juce::Label::textColourId, ivory);
        addAndMakeVisible(label);
    };

    setupLabel(volumeLabel, "MASTER");
    setupLabel(toneLabel, "TONE");
    setupLabel(widthLabel, "STEREO WIDTH");

    for (auto* knob : { &volumeKnob, &toneKnob, &widthKnob })
    {
        knob->setColour(juce::Slider::rotarySliderFillColourId, accent);
        knob->setColour(juce::Slider::rotarySliderOutlineColourId, panelLight);
        knob->setColour(juce::Slider::thumbColourId, ivory);
        knob->setColour(juce::Slider::textBoxTextColourId, ivory);
        knob->setColour(juce::Slider::textBoxBackgroundColourId, panel);
        addAndMakeVisible(*knob);
    }

    volumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        p.parameters, "masterVolume", volumeKnob);
    toneAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        p.parameters, "tone", toneKnob);
    widthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        p.parameters, "stereoWidth", widthKnob);

    loadButton.setColour(juce::TextButton::buttonColourId, accent);
    loadButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    loadButton.setEnabled(false);
    loadButton.setTooltip("Sample library loading will be enabled with the sampler engine.");
    addAndMakeVisible(loadButton);

    presetButton.setColour(juce::TextButton::buttonColourId, panelLight);
    presetButton.setColour(juce::TextButton::textColourOffId, ivory);
    presetButton.setEnabled(false);
    addAndMakeVisible(presetButton);
}

void RedPianoAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(background);

    auto bounds = getLocalBounds().toFloat();
    juce::ColourGradient bg(background, 0.0f, 0.0f, juce::Colour(0xff20242b),
                             0.0f, (float) getHeight(), false);
    g.setGradientFill(bg);
    g.fillAll();

    g.setColour(accent);
    g.fillRect(0, 0, getWidth(), 5);

    g.setColour(panel);
    g.fillRoundedRectangle(28.0f, 105.0f, (float) getWidth() - 56.0f, 112.0f, 12.0f);
    g.fillRoundedRectangle(28.0f, 238.0f, (float) getWidth() - 56.0f, 365.0f, 12.0f);

    g.setColour(panelLight);
    g.drawRoundedRectangle(28.0f, 105.0f, (float) getWidth() - 56.0f, 112.0f, 12.0f, 1.0f);
    g.drawRoundedRectangle(28.0f, 238.0f, (float) getWidth() - 56.0f, 365.0f, 12.0f, 1.0f);

    g.setColour(muted);
    g.setFont(11.0f);
    g.drawText("INSTRUMENT", 52, 124, 130, 18, juce::Justification::left);
    g.drawText("PIANO ENGINE", 52, 257, 180, 18, juce::Justification::left);
    g.drawText("A PREMIUM SAMPLE-BASED PIANO INSTRUMENT", 52, getHeight() - 31,
               getWidth() - 104, 16, juce::Justification::centred);
    juce::ignoreUnused(bounds);
}

void RedPianoAudioProcessorEditor::resized()
{
    brandLabel.setBounds(48, 25, 82, 48);
    instrumentLabel.setBounds(126, 25, 150, 48);
    statusLabel.setBounds(52, 67, 420, 22);

    presetButton.setBounds(getWidth() - 270, 36, 145, 42);
    loadButton.setBounds(getWidth() - 112, 36, 64, 42);

    const int knobY = 330;
    const int knobSize = 150;
    const int center = getWidth() / 2;
    volumeLabel.setBounds(center - 285, 292, 150, 24);
    toneLabel.setBounds(center - 75, 292, 150, 24);
    widthLabel.setBounds(center + 135, 292, 150, 24);
    volumeKnob.setBounds(center - 285, knobY, knobSize, knobSize);
    toneKnob.setBounds(center - 75, knobY, knobSize, knobSize);
    widthKnob.setBounds(center + 135, knobY, knobSize, knobSize);
}
