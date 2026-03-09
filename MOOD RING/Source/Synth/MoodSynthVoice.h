/*
  ==============================================================================
    MoodSynthVoice.h - Synthesizer voice for MOOD RING
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include "Core/MoodMapper.h"

namespace mooodring {

class MoodSynthVoice : public juce::SynthesiserVoice
{
public:
    MoodSynthVoice();
    ~MoodSynthVoice() override;
    
    bool canPlaySound(juce::SynthesiserSound* sound) override;
    void startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound*, int currentPitchWheelPosition) override;
    void stopNote(float velocity, bool allowTailOff) override;
    void pitchWheelMoved(int newPitchWheelValue) override;
    void controllerMoved(int controllerNumber, int newControllerValue) override;
    
    void renderNextBlock(juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples) override;
    
    // Update from mood parameters
    void setFilterParams(double cutoff, double resonance);
    void setEnvelopeParams(double attack, double decay, double sustain, double release);
    
private:
    // Oscillator
    juce::dsp::Oscillator<float> oscillator;
    juce::dsp::Oscillator<float> subOscillator;
    
    // Filter
    juce::dsp::StateVariableFilter<float> filter;
    
    // Envelope (ADSR)
    juce::dsp::ADSR<float> envelope;
    juce::dsp::ADSR<float> filterEnvelope;
    
    // Gain
    juce::dsp::Gain<float> gain;
    
    // Current note info
    double currentFrequency = 440.0;
    float currentVelocity = 0.0f;
    
    // Parameters
    double filterCutoff = 1000.0;
    double filterResonance = 0.5;
};

} // namespace mooodring
