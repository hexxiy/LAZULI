/*
  ==============================================================================
    OscillatorBank.cpp - Modular oscillator bank implementation
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#include "OscillatorBank.h"

namespace mooodring {

// ============================================================================
// OscillatorModule
// ============================================================================

OscillatorModule::OscillatorModule()
{
    oscillator.initialise([] (float x) { return std::sin(x); }, 128);
}

OscillatorModule::~OscillatorModule()
{
    oscillator.stop();
}

void OscillatorModule::prepare(double sr, int samplesPerBlock)
{
    sampleRate = sr;
    blockSize = samplesPerBlock;
    
    oscillator.setSampleRate(sr);
    gain.setGainLinear(level);
    gain.prepare({ sr, (juce::uint32)samplesPerBlock, 1 });
    
    updateOscillator();
}

void OscillatorModule::reset()
{
    oscillator.reset();
}

void OscillatorModule::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;
    
    auto* output = buffer.getWritePointer(0);
    auto numSamples = buffer.getNumSamples();
    
    for (int i = 0; i < numSamples; ++i)
    {
        output[i] = oscillator.processSample(output[i]);
    }
    
    outputLevel = oscillator.processSample(0.0f);
}

void OscillatorModule::setFrequency(double freq)
{
    frequency = freq;
    oscillator.setFrequency((float)freq);
}

void OscillatorModule::setDetune(double cents)
{
    detune = cents;
    oscillator.setDetune((float)cents);
}

void OscillatorModule::setLevel(double lvl)
{
    level = lvl;
    gain.setGainLinear((float)lvl);
}

void OscillatorModule::setWaveform(WaveformType type)
{
    if (currentWaveform == type) return;
    currentWaveform = type;
    updateOscillator();
}

void OscillatorModule::updateOscillator()
{
    switch (currentWaveform)
    {
        case WaveformType::Sine:
            oscillator.initialise([] (float x) { return std::sin(x); }, 128);
            break;
        case WaveformType::Triangle:
            oscillator.initialise([] (float x) { return (2.0f / juce::float_Pi) * std::asin(std::sin(x)); }, 128);
            break;
        case WaveformType::Sawtooth:
            oscillator.initialise([] (float x) { return (2.0f / juce::float_Pi) * (x / 2.0f - std::floor(x / juce::float_Pi + 0.5f)); }, 128);
            break;
        case WaveformType::Square:
            oscillator.initialise([] (float x) { return std::sin(x) > 0.0f ? 1.0f : -1.0f; }, 128);
            break;
        case WaveformType::Noise:
            // Noise handled separately
            break;
    }
}

// ============================================================================
// OscillatorBank
// ============================================================================

OscillatorBank::OscillatorBank(int numOscillators)
{
    for (int i = 0; i < numOscillators; ++i)
    {
        oscillators.add(new OscillatorModule());
    }
}

OscillatorBank::~OscillatorBank()
{
}

void OscillatorBank::prepare(double sampleRate, int samplesPerBlock)
{
    DSPModule::prepare(sampleRate, samplesPerBlock);
    
    for (auto* osc : oscillators)
    {
        osc->prepare(sampleRate, samplesPerBlock);
    }
    
    masterGain.setGainLinear(masterLevel);
    masterGain.prepare({ sampleRate, (juce::uint32)samplesPerBlock, 1 });
}

void OscillatorBank::reset()
{
    for (auto* osc : oscillators)
    {
        osc->reset();
    }
    masterGain.reset();
}

void OscillatorBank::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;
    
    // Mix all oscillators into buffer
    juce::AudioBuffer<float> tempBuffer = buffer;
    tempBuffer.clear();
    
    for (auto* osc : oscillators)
    {
        if (osc->isModuleEnabled())
        {
            osc->process(tempBuffer);
            buffer.addFrom(0, 0, tempBuffer, 0, 0, buffer.getNumSamples());
        }
    }
    
    // Apply master gain
    masterGain.process(juce::dsp::ProcessContextReplacing<float>(buffer));
}

void OscillatorBank::setFrequency(double freq)
{
    baseFrequency = freq;
    for (auto* osc : oscillators)
    {
        osc->setFrequency(freq);
    }
}

void OscillatorBank::setDetune(double baseDetune, double spread)
{
    for (int i = 0; i < oscillators.size(); ++i)
    {
        double detune = baseDetune + (i * spread) - (oscillators.size() * spread / 2.0);
        oscillators[i]->setDetune(detune);
    }
}

void OscillatorBank::setMix(double osc1, double osc2, double osc3)
{
    if (oscillators.size() >= 1) oscillators[0]->setLevel(osc1);
    if (oscillators.size() >= 2) oscillators[1]->setLevel(osc2);
    if (oscillators.size() >= 3) oscillators[2]->setLevel(osc3);
}

void OscillatorBank::setWaveform(WaveformType type)
{
    for (auto* osc : oscillators)
    {
        osc->setWaveform(type);
    }
}

OscillatorModule* OscillatorBank::getOscillator(int index)
{
    if (index >= 0 && index < oscillators.size())
        return oscillators[index];
    return nullptr;
}

} // namespace mooodring
