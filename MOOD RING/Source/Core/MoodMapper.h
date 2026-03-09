/*
  ==============================================================================
    MoodMapper.h - Maps mood slider to synthesis parameters
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include "ScaleManager.h"
#include "DSP/DSPChain.h"

namespace mooodring {

enum class DualityType
{
    Dark_Light,
    Sad_Happy,
    Calm_Aggressive
};

struct MoodParameters
{
    // Synthesis
    double filterCutoff = 1000.0;
    double filterResonance = 0.5;
    double oscillatorMix = 0.5;
    
    // Effects
    double reverbMix = 0.3;
    double reverbSize = 0.5;
    double distortionDrive = 0.0;
    
    // Sequencer
    double noteDensity = 0.5;
    double rhythmIntensity = 0.5;
    double pitchVariance = 0.0;
    
    // Scale
    ScaleType scale = ScaleType::Minor;
    int rootNote = 60; // Middle C
    
    // Tempo
    double tempo = 120.0;
};

class MoodMapper
{
public:
    MoodMapper();
    
    // Update mood from slider value
    void setDuality(DualityType type);
    void setMoodValue(float value); // 0-1
    
    // Get current parameters
    const MoodParameters& getParameters() const { return params; }
    
    // Duality labels
    static const char* getDualityLabelA(DualityType type);
    static const char* getDualityLabelB(DualityType type);

private:
    DualityType currentDuality = DualityType::Dark_Light;
    float moodValue = 0.5f;
    MoodParameters params;
    
    void updateParameters();
    
    // Individual mappings
    void mapDarkLight(float mood);
    void mapSadHappy(float mood);
    void mapCalmAggressive(float mood);
};

} // namespace mooodring
