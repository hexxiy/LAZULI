/*
  ==============================================================================
    DSPChain.h - Container for DSP modules
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include "DSPModule.h"
#include "OscillatorBank.h"
#include "FilterModule.h"
#include "ReverbModule.h"
#include "DistortionModule.h"

namespace mooodring {

/** Complete synth voice signal chain */
class VoiceDSPChain
{
public:
    VoiceDSPChain();
    ~VoiceDSPChain();
    
    void prepare(double sampleRate, int samplesPerBlock);
    void reset();
    
    // Individual module access
    OscillatorBank& getOscillators() { return oscillators; }
    FilterModule& getFilter() { return filter; }
    DistortionModule& getDistortion() { return distortion; }
    ReverbModule& getReverb() { return reverb; }
    
    // Process audio through entire chain
    void process(juce::AudioBuffer<float>& buffer);
    
private:
    OscillatorBank oscillators;
    FilterModule filter;
    DistortionModule distortion;
    ReverbModule reverb;
    
    juce::dsp::Gain<float> masterGain;
};

/** Global effects chain for the plugin */
class GlobalEffectsChain
{
public:
    GlobalEffectsChain();
    ~GlobalEffectsChain();
    
    void prepare(double sampleRate, int samplesPerBlock);
    void reset();
    
    ReverbModule& getReverb() { return reverb; }
    DistortionModule& getDistortion() { return distortion; }
    
    // Effects order: Pre-fx → voices → post-fx
    void processPreFX(juce::AudioBuffer<float>& buffer);
    void processPostFX(juce::AudioBuffer<float>& buffer);
    
private:
    DistortionModule preFX;
    ReverbModule reverb;
    DistortionModule postFX;
    
    // Effect chain order is configurable
};

} // namespace mooodring
