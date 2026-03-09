/*
  ==============================================================================
    MoodSequencer.h - Algorithmic sequencer for MOOD RING
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "Core/ScaleManager.h"
#include "Core/MoodMapper.h"

namespace mooodring {

struct SequencerNote
{
    int midiNote = 60;
    float velocity = 0.8f;
    int duration = 100; // ms
    bool active = true;
};

class MoodSequencer
{
public:
    MoodSequencer();
    
    // Transport
    void setPlaying(bool play);
    bool isPlaying() const { return playing; }
    
    // Tempo
    void setTempo(double bpm);
    double getTempo() const { return tempo; }
    
    // Mood/Scale
    void setMoodParameters(const MoodParameters& params);
    
    // Audio callback
    void process(juce::MidiBuffer& midiMessages, int sampleRate);
    
    // Reset
    void reset();
    
    // Pattern generation
    void generatePattern();
    
private:
    bool playing = false;
    double tempo = 120.0;
    int currentStep = 0;
    int samplesUntilNextStep = 0;
    
    // Pattern data
    juce::Array<SequencerNote> pattern;
    int numSteps = 8;
    
    // Mood parameters
    MoodParameters moodParams;
    ScaleManager scaleManager;
    
    // Generate note for step based on mood
    SequencerNote generateNote(int step);
    
    // Timing
    double getStepDurationSamples(int sampleRate) const;
};

} // namespace mooodring
