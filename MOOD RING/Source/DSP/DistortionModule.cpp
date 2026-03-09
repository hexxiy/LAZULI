/*
  ==============================================================================
    DistortionModule.cpp - Modular distortion implementation
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#include "DistortionModule.h"
#include <cmath>

namespace mooodring {

DistortionModule::DistortionModule()
{
}

DistortionModule::~DistortionModule()
{
}

void DistortionModule::prepare(double sampleRate, int samplesPerBlock)
{
    DSPModule::prepare(sampleRate, samplesPerBlock);
    
    auto spec = juce::dsp::ProcessSpec();
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32)samplesPerBlock;
    spec.numChannels = 1;
    
    waveshaper.prepare(spec);
    inputGain.prepare(spec);
    outputGain.prepare(spec);
    dryWet.prepare(spec);
    
    updateCurve();
    updateGains();
}

void DistortionModule::reset()
{
    waveshaper.reset();
    inputGain.reset();
    outputGain.reset();
    dryWet.reset();
}

void DistortionModule::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled || settings.drive < 0.001) return;
    
    juce::dsp::ProcessContextReplacing<float> context(buffer);
    waveshaper.process(context);
}

void DistortionModule::setDrive(double amount)
{
    settings.drive = juce::jlimit(0.0, 1.0, amount);
    updateGains();
    updateCurve();
}

void DistortionModule::setMix(double wetDry)
{
    settings.mix = juce::jlimit(0.0, 1.0, wetDry);
    updateGains();
}

void DistortionModule::setTone(double t)
{
    settings.tone = juce::jlimit(0.0, 1.0, t);
    // Could add EQ here if needed
}

void DistortionModule::setType(DistortionType type)
{
    settings.type = type;
    updateCurve();
}

void DistortionModule::updateCurve()
{
    // Create distortion curve based on type and drive
    auto drive = (float)settings.drive;
    auto curve = std::vector<float>();
    
    const int tableSize = 128;
    curve.resize(tableSize);
    
    switch (settings.type)
    {
        case DistortionType::SoftClip:
            for (int i = 0; i < tableSize; ++i)
            {
                float x = (float)(i - tableSize/2) / (float)(tableSize/2);
                x *= (1.0f + drive * 10.0f);
                curve[i] = std::tanh(x);
            }
            break;
            
        case DistortionType::HardClip:
            for (int i = 0; i < tableSize; ++i)
            {
                float x = (float)(i - tableSize/2) / (float)(tableSize/2);
                x *= (1.0f + drive * 10.0f);
                curve[i] = std::min(1.0f, std::max(-1.0f, x));
            }
            break;
            
        case DistortionType::Sigmoid:
            for (int i = 0; i < tableSize; ++i)
            {
                float x = (float)(i - tableSize/2) / (float)(tableSize/2);
                x *= (1.0f + drive * 10.0f);
                curve[i] = 1.0f / (1.0f + std::exp(-x));
            }
            break;
            
        case DistortionType::TanH:
            for (int i = 0; i < tableSize; ++i)
            {
                float x = (float)(i - tableSize/2) / (float)(tableSize/2);
                x *= (1.0f + drive * 5.0f);
                curve[i] = std::tanh(x * 2.0f);
            }
            break;
            
        case DistortionType::Waveshape:
        default:
            for (int i = 0; i < tableSize; ++i)
            {
                float x = (float)(i - tableSize/2) / (float)(tableSize/2);
                x *= (1.0f + drive * 8.0f);
                curve[i] = std::sin(x);
            }
            break;
    }
    
    waveshaper.function = curve;
}

void DistortionModule::updateGains()
{
    // Input gain increases with drive
    float inGain = 1.0f + settings.drive * 10.0f;
    inputGain.setGainLinear(inGain);
    
    // Output gain compensates
    float outGain = 1.0f / inGain;
    outputGain.setGainLinear(outGain);
    
    // Dry/wet mix
    dryWet.setGainLinear((float)settings.mix);
}

} // namespace mooodring
