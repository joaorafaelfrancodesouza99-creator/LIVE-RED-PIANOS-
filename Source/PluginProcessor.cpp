#include "PluginProcessor.h"
#include "PluginEditor.h"

RedPianoAudioProcessor::RedPianoAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "RED_PIANO_STATE", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout
RedPianoAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "masterVolume", "Master Volume",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.8f));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "tone", "Tone",
        juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "stereoWidth", "Stereo Width",
        juce::NormalisableRange<float>(0.0f, 1.5f, 0.001f), 1.0f));
    return layout;
}

void RedPianoAudioProcessor::prepareToPlay(double, int) {}
void RedPianoAudioProcessor::releaseResources() {}

bool RedPianoAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto output = layouts.getMainOutputChannelSet();
    return output == juce::AudioChannelSet::mono()
        || output == juce::AudioChannelSet::stereo();
}

void RedPianoAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                          juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused(midiMessages);

    // The sampler voice engine will be added in the next implementation stage.
    // Keep the instrument silent rather than generating a placeholder synth tone.
    buffer.clear();
}

juce::AudioProcessorEditor* RedPianoAudioProcessor::createEditor()
{
    return new RedPianoAudioProcessorEditor(*this);
}

void RedPianoAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void RedPianoAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new RedPianoAudioProcessor();
}
