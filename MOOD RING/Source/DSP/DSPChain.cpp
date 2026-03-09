/*
  ==============================================================================
    DSPChain.cpp - Container implementation
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#include "DSPChain.h"

namespace mooodring {

// ============================================================================
// VoiceDSPChain
// ============================================================================

VoiceDSPChain::VoiceDSPChain()
{
}

VoiceDSPChain::~VoiceDSPChain()
{
}

void VoiceDSPChain::prepare(double sampleRate, int samplesPerBlock)
{
    oscillators.prepare(sampleRate, samplesPerBlock);
    filter.prepare(sampleRate, samplesPerBlock);
    distortion.prepare(sampleRate, samplesPerBlock);
    reverb.prepare(sampleRate, samplesPerBlock);
    
    masterGain.setGainLinear(0.5f);
    masterGain.prepare({ sampleRate, (juce::uint32)samplesPerBlock, 1 });
}

void VoiceDSPChain::reset()
{
    oscillators.reset();
    filter.reset();
    distortion.reset();
    reverb.reset();
    masterGain.reset();
}

void VoiceDSPChain::process(juce::AudioBuffer<float>& buffer)
{
    // Signal flow: Osc → Filter → Distortion → Reverb → Master
    oscillators.process(buffer);
    filter.process(buffer);
    distortion.process(buffer);
    reverb.process(buffer);
    masterGain.process(juce::dsp::ProcessContextReplacing<float>(buffer));
}

// ============================================================================
// GlobalEffectsChain
// ============================================================================

GlobalEffectsChain::GlobalEffectsChain()
{
}

GlobalEffectsChain::~GlobalEffectsChain()
{
}

void GlobalEffectsChain::prepare(double sampleRate, int samplesPerBlock)
{
    preFX.prepare(sampleRate, samplesPerBlock);
    reverb.prepare(sampleRate, samplesPerBlock);
    postFX.prepare(sampleRate, samplesPerBlock);
}

void GlobalEffectsChain::reset()
{
    preFX.reset();
    reverb.reset();
    postFX.reset();
}

void GlobalEffectsChain::processPreFX(juce::AudioBuffer<float>& buffer)
{
    preFX.process(buffer);
}

void GlobalEffectsChain::processPostFX(juce::AudioBuffer<float>& buffer)
{
    reverb.process(buffer);
    postFX.process(buffer);
}

} // namespace mooodring
