/*
  ==============================================================================
    MoodRingProcessor.h - Main audio processor
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include "Synth/MoodSynthVoice.h"
#include "Sequencer/MoodSequencer.h"
#include "Core/MoodMapper.h"
#include "DSP/DSPChain.h"

namespace mooodring {

class MoodRingProcessor : public juce::AudioProcessor
{
public:
    MoodRingProcessor();
    ~MoodRingProcessor() override;
    
    // AudioProcessor overrides
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiBuffer) override;
    
    // Editor
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    
    // Program
    const juce::String getProgramName(int index) override;
    void setProgramName(int index, const juce::String& name) override;
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int index) override {}
    
    // State
    juce::ApplicationState getState() const { return juce::ApplicationState(); }
    void setState(const juce::ApplicationState& state) {}
    
    // Get current values
    float getMoodValue() const { return moodValue; }
    DualityType getDuality() const { return currentDuality; }
    bool isPlaying() const { return sequencer.isPlaying(); }
    double getTempo() const { return sequencer.getTempo(); }

private:
    // Synthesizer
    juce::Synthesiser synth;
    static constexpr int numVoices = 8;
    
    // Sequencer
    MoodSequencer sequencer;
    
    // Mood mapping
    MoodMapper moodMapper;
    float moodValue = 0.5f;
    DualityType currentDuality = DualityType::Dark_Light;
    
    // Global effects
    GlobalEffectsChain effectsChain;
    
    // Parameters
    double currentSampleRate = 44100.0;
    
    // Initialize synth
    void initializeSynth();
    
    // Handle parameter changes
    void updateMoodParameters();
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MoodRingProcessor)
};

} // namespace mooodring
