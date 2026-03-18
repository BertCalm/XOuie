#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <cmath>

// =============================================================================
// OuieEngine — Duophonic hammerhead synth | STRIFE <-> LOVE axis
//
// Identity : Hammerhead Steel #708090
// Param prefix : ouie_
// Engine ID : Ouie
//
// DSP implementation: Opus session pending
//
// Design pillars:
//   - Duophonic (2 independent voices, Head A + Head B — like the two lobes
//     of a hammerhead's cephalofoil)
//   - STRIFE <-> LOVE macro axis: dissonance / beating / tension at STRIFE end;
//     consonance / locking / warmth at LOVE end
//   - Head A and Head B each have their own filter + envelope, coupled through
//     the STRIFE<->LOVE axis
//   - SENSE macro: lateral-line receptor simulation — velocity sensitivity shape
//   - SWEEP macro: cephalofoil scan — stereo field sweep rate
//
// Parameter prefix: ouie_
// Example params: ouie_strifeLove, ouie_headADetune, ouie_headBDetune,
//                 ouie_senseMacro, ouie_sweepMacro, ouie_filterCutoff,
//                 ouie_headADecay, ouie_headBDecay
// =============================================================================

namespace xouie {

class OuieEngine
{
public:
    OuieEngine() = default;
    ~OuieEngine() = default;

    //--------------------------------------------------------------------------
    // Identity
    //--------------------------------------------------------------------------
    static const char* getEngineId() noexcept { return "Ouie"; }
    static const char* getParamPrefix() noexcept { return "ouie_"; }
    static const char* getAccentColor() noexcept { return "#708090"; }  // Hammerhead Steel

    //--------------------------------------------------------------------------
    // Lifecycle (stubs — Opus DSP session pending)
    //--------------------------------------------------------------------------
    void prepare (double sampleRate, int maxBlockSize)
    {
        currentSampleRate = sampleRate;
        currentBlockSize  = maxBlockSize;
        // TODO: initialize Head A / Head B voices, coupled filter pair,
        //       STRIFE<->LOVE crossfade logic, lateral-line LFO
    }

    void releaseResources()
    {
        // TODO: free voice resources
    }

    void reset()
    {
        // TODO: reset all Head A + Head B state (oscillators, envelopes, filters)
    }

    //--------------------------------------------------------------------------
    // Render (stub)
    //--------------------------------------------------------------------------
    void renderBlock (juce::AudioBuffer<float>& buffer,
                      juce::MidiBuffer& midiMessages)
    {
        // TODO: duophonic voice allocation, STRIFE<->LOVE coupling,
        //       cephalofoil stereo sweep, lateral-line velocity shaping
        buffer.clear();
        juce::ignoreUnused (midiMessages);
    }

    //--------------------------------------------------------------------------
    // Parameter layout (stub — returns empty layout until Opus session)
    //--------------------------------------------------------------------------
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
    {
        juce::AudioProcessorValueTreeState::ParameterLayout layout;
        // TODO: add ouie_ prefixed parameters
        // e.g. ouie_strifeLove, ouie_headADetune, ouie_headBDetune,
        //      ouie_senseMacro, ouie_sweepMacro, ouie_filterCutoff,
        //      ouie_headADecay, ouie_headBDecay, ouie_lfoRate
        return layout;
    }

private:
    double currentSampleRate = 44100.0;
    int    currentBlockSize  = 512;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OuieEngine)
};

} // namespace xouie
