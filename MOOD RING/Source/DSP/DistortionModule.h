/*
  ==============================================================================
    DistortionModule.h - Modular distortion/saturation effect
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include "DSPModule.h"
#include <juce_dsp/juce_dsp.h>

namespace mooodring {

enum class DistortionType
{
    SoftClip,
    HardClip,
    Sigmoid,
    TanH,
    Waveshape
};

struct DistortionSettings
{
    DistortionType type = DistortionType::SoftClip;
    double drive = 0.0;        // 0-1
    double mix = 1.0;          // 0-1 (dry/wet)
    double tone = 0.5;         // 0-1 (low/high)
};

/** Distortion module with multiple algorithms */
class DistortionModule : public DSPModule
{
public:
    DistortionModule();
    ~DistortionModule() override;
    
    void prepare(double sampleRate, int samplesPerBlock) override;
    void reset() override;
    void process(juce::AudioBuffer<float>& buffer) override;
    juce::String getName() const override { return "Distortion"; }
    
    // Parameter control
    void setDrive(double amount);
    void setMix(double wetDry);
    void setTone(double t);
    void setType(DistortionType type);
    
    // Get drive level for visualization
    double getDrive() const { return settings.drive; }

private:
    juce::dsp::WaveShaper<float> waveshaper;
    juce::dsp::Gain<float> inputGain;
    juce::dsp::Gain<float> outputGain;
    juce::dsp::Gain<float> dryWet;
    
    DistortionSettings settings;
    
    void updateCurve();
    void updateGains();
};

} // namespace mooodring
