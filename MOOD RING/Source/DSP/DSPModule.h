/*
  ==============================================================================
    DSPModule.h - Base class for all DSP modules
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

namespace mooodring {

/** Base class for all DSP modules in the signal chain */
class DSPModule
{
public:
    DSPModule() = default;
    virtual ~DSPModule() = default;
    
    /** Called when sample rate changes */
    virtual void prepare(double sampleRate, int samplesPerBlock) = 0;
    
    /** Reset module state */
    virtual void reset() = 0;
    
    /** Process audio block */
    virtual void process(juce::AudioBuffer<float>& buffer) = 0;
    
    /** Get module name */
    virtual juce::String getName() const = 0;
    
    /** Enable/disable module */
    void setEnabled(bool shouldBeEnabled) { enabled = shouldBeEnabled; }
    bool isModuleEnabled() const { return enabled; }

protected:
    double sampleRate = 44100.0;
    int blockSize = 512;
    bool enabled = true;
};

} // namespace mooodring
