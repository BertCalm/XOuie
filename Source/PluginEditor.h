#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

// =============================================================================
// XOuieEditor — stub editor
// Accent: Hammerhead Steel #708090
// Full Gallery Model UI: Opus session pending
// =============================================================================

class XOuieEditor : public juce::AudioProcessorEditor
{
public:
    explicit XOuieEditor (XOuieProcessor& p);
    ~XOuieEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    XOuieProcessor& processorRef;

    // Accent color: Hammerhead Steel #708090
    static constexpr uint32_t kAccentColor = 0xFF708090;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (XOuieEditor)
};
