/*
  ==============================================================================
    FilterModule.cpp - Modular filter implementation
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#include "FilterModule.h"

namespace mooodring {

FilterModule::FilterModule()
{
}

FilterModule::~FilterModule()
{
}

void FilterModule::prepare(double sampleRate, int samplesPerBlock)
{
    DSPModule::prepare(sampleRate, samplesPerBlock);
    
    filter.reset();
    filter.prepare({ sampleRate, (juce::uint32)samplesPerBlock, 1, 1 });
    
    updateFilter();
}

void FilterModule::reset()
{
    filter.reset();
}

void FilterModule::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;
    
    juce::dsp::ProcessContextReplacing<float> context(buffer);
    filter.process(context);
}

void FilterModule::setCutoff(double freq)
{
    cutoff = juce::jlimit(20.0, 20000.0, freq);
    updateFilter();
}

void FilterModule::setResonance(double res)
{
    resonance = juce::jlimit(0.0, 1.0, res);
    updateFilter();
}

void FilterModule::setDrive(double drv)
{
    drive = juce::jlimit(0.0, 1.0, drv);
    updateFilter();
}

void FilterModule::setFilterType(FilterType type)
{
    settings.type = type;
    updateFilter();
}

void FilterModule::updateFilter()
{
    // Set filter type
    switch (settings.type)
    {
        case FilterType::LowPass:
            filter.setType(juce::dsp::StateVariableFilter<float>::Type::lowPass);
            break;
        case FilterType::HighPass:
            filter.setType(juce::dsp::StateVariableFilter<float>::Type::highPass);
            break;
        case FilterType::BandPass:
            filter.setType(juce::dsp::StateVariableFilter<float>::Type::bandPass);
            break;
        case FilterType::Notch:
            filter.setType(juce::dsp::StateVariableFilter<float>::Type::notch);
            break;
    }
    
    // Set parameters
    filter.setCutoffFrequency((float)cutoff);
    filter.setResonance((float)(resonance * 10.0f)); // Scale to reasonable range
}

} // namespace mooodring
