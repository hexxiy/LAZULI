/*
  ==============================================================================
    OscillatorBank.h - Modular oscillator bank
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include "DSPModule.h"
#include <juce_dsp/juce_dsp.h>

namespace mooodring {

enum class WaveformType
{
    Sine,
    Triangle,
    Sawtooth,
    Square,
    Noise
};

struct OscillatorSettings
{
    double frequency = 220.0;
    double detune = 0.0;
    double level = 1.0;
    WaveformType waveform = WaveformType::Sawtooth;
};

/** Modular oscillator with multiple waveform options */
class OscillatorModule : public DSPModule
{
public:
    OscillatorModule();
    ~OscillatorModule() override;
    
    void prepare(double sampleRate, int samplesPerBlock) override;
    void reset() override;
    void process(juce::AudioBuffer<float>& buffer) override;
    juce::String getName() const override { return "Oscillator"; }
    
    // Parameter control
    void setFrequency(double freq);
    void setDetune(double cents);
    void setLevel(double lvl);
    void setWaveform(WaveformType type);
    
    // Get current output (for routing to filters, etc.)
    float getOutput() const { return outputLevel; }
    
private:
    juce::dsp::Oscillator<float> oscillator;
    juce::dsp::Gain<float> gain;
    
    double frequency = 220.0;
    double detune = 0.0;
    double level = 1.0;
    WaveformType currentWaveform = WaveformType::Sawtooth;
    
    float outputLevel = 0.0f;
    
    void updateOscillator();
};

/** Bank of multiple detuned oscillators for richer sound */
class OscillatorBank : public DSPModule
{
public:
    OscillatorBank(int numOscillators = 3);
    ~OscillatorBank() override;
    
    void prepare(double sampleRate, int samplesPerBlock) override;
    void reset() override;
    void process(juce::AudioBuffer<float>& buffer) override;
    juce::String getName() const override { return "OscillatorBank"; }
    
    // Control all oscillators
    void setFrequency(double freq);
    void setDetune(double baseDetune, double spread = 10.0);
    void setMix(double osc1, double osc2, double osc3);
    void setWaveform(WaveformType type);
    
    // Individual oscillator control
    OscillatorModule* getOscillator(int index);
    
private:
    juce::OwnedArray<OscillatorModule> oscillators;
    juce::dsp::Gain<float> masterGain;
    
    double baseFrequency = 220.0;
    float masterLevel = 0.7f;
};

} // namespace mooodring
