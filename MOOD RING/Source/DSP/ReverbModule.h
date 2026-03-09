/*
  ==============================================================================
    ReverbModule.h - Modular reverb effect
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include "DSPModule.h"
#include <juce_dsp/juce_dsp.h>

namespace mooodring {

struct ReverbSettings
{
    double roomSize = 0.5;      // 0-1
    double damping = 0.5;        // 0-1
    double wetLevel = 0.3;      // 0-1
    double dryLevel = 0.7;       // 0-1
    double width = 1.0;          // 0-1
    double freezeMode = 0.0;     // 0-1
};

/** Reverb module using JUCE's built-in reverb */
class ReverbModule : public DSPModule
{
public:
    ReverbModule();
    ~ReverbModule() override;
    
    void prepare(double sampleRate, int samplesPerBlock) override;
    void reset() override;
    void process(juce::AudioBuffer<float>& buffer) override;
    juce::String getName() const override { return "Reverb"; }
    
    // Parameter control
    void setRoomSize(double size);
    void setDamping(double damp);
    void setWetLevel(double wet);
    void setDryLevel(double dry);
    void setWidth(double wd);
    
    // Convenience
    void setMix(double wetDry); // 0 = dry, 1 = wet
    
    // Get current wet level for visualization
    double getWetLevel() const { return settings.wetLevel; }

private:
    juce::dsp::Reverb reverb;
    ReverbSettings settings;
    
    void updateParameters();
};

} // namespace mooodring
