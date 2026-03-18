#include "PluginProcessor.h"
#include "PluginEditor.h"

XOuieProcessor::XOuieProcessor()
    : AudioProcessor (BusesProperties()
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "XOuie", createLayout())
{
}

XOuieProcessor::~XOuieProcessor() {}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout XOuieProcessor::createLayout()
{
    return xouie::OuieEngine::createParameterLayout();
}

//==============================================================================
void XOuieProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    engine.prepare (sampleRate, samplesPerBlock);
}

void XOuieProcessor::releaseResources()
{
    engine.releaseResources();
}

bool XOuieProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return true;
}

void XOuieProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                    juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    engine.renderBlock (buffer, midiMessages);
}

//==============================================================================
juce::AudioProcessorEditor* XOuieProcessor::createEditor()
{
    return new XOuieEditor (*this);
}

//==============================================================================
void XOuieProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void XOuieProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new XOuieProcessor();
}
