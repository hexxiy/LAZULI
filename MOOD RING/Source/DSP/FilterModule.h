/*
  ==============================================================================
    FilterModule.h - Modular filter (LP/HP/BP)
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include "DSPModule.h"
#include <juce_dsp/juce_dsp.h>

namespace mooodring {

enum class FilterType
{
    LowPass,
    HighPass,
    BandPass,
    Notch
};

struct FilterSettings
{
    FilterType type = FilterType::LowPass;
    double cutoff = 1000.0;      // Hz
    double resonance = 0.5;       // 0-1
    double drive = 0.0;          // 0-1
};

/** State variable filter module */
class FilterModule : public DSPModule
{
public:
    FilterModule();
    ~FilterModule() override;
    
    void prepare(double sampleRate, int samplesPerBlock) override;
    void reset() override;
    void process(juce::AudioBuffer<float>& buffer) override;
    juce::String getName() const override { return "Filter"; }
    
    // Parameter control
    void setCutoff(double freq);
    void setResonance(double res);
    void setDrive(double drv);
    void setFilterType(FilterType type);
    
    // Get current cutoff for visualization
    double getCutoff() const { return cutoff; }
    
private:
    juce::dsp::StateVariableFilter<float> filter;
    FilterSettings settings;
    
    double cutoff = 1000.0;
    double resonance = 0.5;
    double drive = 0.0;
    
    void updateFilter();
};

} // namespace mooodring
