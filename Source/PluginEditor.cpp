#include "PluginEditor.h"

XOuieEditor::XOuieEditor (XOuieProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    setSize (800, 500);
}

XOuieEditor::~XOuieEditor() {}

void XOuieEditor::paint (juce::Graphics& g)
{
    // Gallery Model shell — warm white background, Hammerhead Steel accent
    g.fillAll (juce::Colour (0xFFF8F6F3));

    // Accent bar
    g.setColour (juce::Colour (kAccentColor));
    g.fillRect (0, 0, getWidth(), 6);

    // Engine name
    g.setColour (juce::Colour (kAccentColor));
    g.setFont (juce::Font ("Space Grotesk", 28.0f, juce::Font::bold));
    g.drawText ("XOuïe", getLocalBounds().reduced (32), juce::Justification::centred, false);

    // Stub label
    g.setColour (juce::Colours::grey);
    g.setFont (14.0f);
    g.drawText ("Duophonic Hammerhead  |  STRIFE \xe2\x86\x94 LOVE  |  DSP: Opus session pending",
                getLocalBounds().reduced (32).translated (0, 40),
                juce::Justification::centred, false);
}

void XOuieEditor::resized() {}
