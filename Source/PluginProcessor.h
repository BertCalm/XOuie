#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "DSP/OuieEngine.h"

// =============================================================================
// XOuieProcessor — JUCE AudioProcessor wrapper
// Engine: Ouie (Duophonic hammerhead synth | STRIFE <-> LOVE axis)
// Accent: Hammerhead Steel #708090
// Param prefix: ouie_
// =============================================================================

class XOuieProcessor : public juce::AudioProcessor
{
public:
    XOuieProcessor();
    ~XOuieProcessor() override;

    //--------------------------------------------------------------------------
    // AudioProcessor interface
    //--------------------------------------------------------------------------
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //--------------------------------------------------------------------------
    // Editor
    //--------------------------------------------------------------------------
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    //--------------------------------------------------------------------------
    // Metadata
    //--------------------------------------------------------------------------
    const juce::String getName() const override { return "XOuie"; }

    bool   acceptsMidi()               const override { return true; }
    bool   producesMidi()              const override { return false; }
    bool   isMidiEffect()              const override { return false; }
    double getTailLengthSeconds()      const override { return 2.0; }

    //--------------------------------------------------------------------------
    // Programs
    //--------------------------------------------------------------------------
    int  getNumPrograms()                             override { return 1; }
    int  getCurrentProgram()                          override { return 0; }
    void setCurrentProgram (int)                      override {}
    const juce::String getProgramName (int)           override { return "Default"; }
    void changeProgramName (int, const juce::String&) override {}

    //--------------------------------------------------------------------------
    // State
    //--------------------------------------------------------------------------
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //--------------------------------------------------------------------------
    // APVTS
    //--------------------------------------------------------------------------
    juce::AudioProcessorValueTreeState apvts;

private:
    xouie::OuieEngine engine;

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (XOuieProcessor)
};
