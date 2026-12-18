#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class RedPianoAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit RedPianoAudioProcessorEditor(RedPianoAudioProcessor&);
    ~RedPianoAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    class PremiumKnob final : public juce::Slider
    {
    public:
        PremiumKnob() { setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
                        setTextBoxStyle(juce::Slider::TextBoxBelow, false, 84, 20); }
    };

    RedPianoAudioProcessor& audioProcessor;
    juce::Label brandLabel, instrumentLabel, statusLabel;
    juce::Label volumeLabel, toneLabel, widthLabel;
    PremiumKnob volumeKnob, toneKnob, widthKnob;
    juce::TextButton loadButton { "LOAD LIBRARY" };
    juce::TextButton presetButton { "INIT PIANO  ▾" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volumeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> toneAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> widthAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RedPianoAudioProcessorEditor)
};
