/*
  ==============================================================================
    ReverbModule.cpp - Modular reverb implementation
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#include "ReverbModule.h"

namespace mooodring {

ReverbModule::ReverbModule()
{
}

ReverbModule::~ReverbModule()
{
}

void ReverbModule::prepare(double sampleRate, int samplesPerBlock)
{
    DSPModule::prepare(sampleRate, samplesPerBlock);
    
    reverb.reset();
    reverb.prepare({ (juce::uint32)sampleRate, (juce::uint32)samplesPerBlock, 1, 1 });
    
    updateParameters();
}

void ReverbModule::reset()
{
    reverb.reset();
}

void ReverbModule::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled || settings.wetLevel <= 0.001) return;
    
    juce::dsp::ProcessContextReplacing<float> context(buffer);
    reverb.process(context);
}

void ReverbModule::setRoomSize(double size)
{
    settings.roomSize = juce::jlimit(0.0, 1.0, size);
    updateParameters();
}

void ReverbModule::setDamping(double damp)
{
    settings.damping = juce::jlimit(0.0, 1.0, damp);
    updateParameters();
}

void ReverbModule::setWetLevel(double wet)
{
    settings.wetLevel = juce::jlimit(0.0, 1.0, wet);
    updateParameters();
}

void ReverbModule::setDryLevel(double dry)
{
    settings.dryLevel = juce::jlimit(0.0, 1.0, dry);
    updateParameters();
}

void ReverbModule::setWidth(double wd)
{
    settings.width = juce::jlimit(0.0, 1.0, wd);
    updateParameters();
}

void ReverbModule::setMix(double wetDry)
{
    wetDry = juce::jlimit(0.0, 1.0, wetDry);
    settings.wetLevel = wetDry;
    settings.dryLevel = 1.0 - wetDry;
    updateParameters();
}

void ReverbModule::updateParameters()
{
    juce::dsp::Reverb::Parameters params;
    params.roomSize = (float)settings.roomSize;
    params.damping = (float)settings.damping;
    params.wetLevel = (float)settings.wetLevel;
    params.dryLevel = (float)settings.dryLevel;
    params.width = (float)settings.width;
    reverb.setParameters(params);
}

} // namespace mooodring
