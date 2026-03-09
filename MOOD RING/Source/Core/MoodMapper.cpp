/*
  ==============================================================================
    MoodMapper.cpp - Maps mood to synthesis parameters
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#include "MoodMapper.h"
#include <cmath>

namespace mooodring {

MoodMapper::MoodMapper()
{
}

void MoodMapper::setDuality(DualityType type)
{
    if (currentDuality != type)
    {
        currentDuality = type;
        updateParameters();
    }
}

void MoodMapper::setMoodValue(float value)
{
    moodValue = juce::jlimit(0.0f, 1.0f, value);
    updateParameters();
}

void MoodMapper::updateParameters()
{
    switch (currentDuality)
    {
        case DualityType::Dark_Light:
            mapDarkLight(moodValue);
            break;
        case DualityType::Sad_Happy:
            mapSadHappy(moodValue);
            break;
        case DualityType::Calm_Aggressive:
            mapCalmAggressive(moodValue);
            break;
    }
}

void MoodMapper::mapDarkLight(float mood)
{
    // Filter: dark = closed (200Hz), light = open (8000Hz)
    params.filterCutoff = 200.0 + (mood * 7800.0);
    
    // Resonance: dark = high, light = low
    params.filterResonance = 1.0 - (mood * 0.7);
    
    // Oscillator mix: dark = square, light = sine
    params.oscillatorMix = mood;
    
    // Reverb: dark = wet (80%), light = dry (20%)
    params.reverbMix = 0.8 - (mood * 0.6);
    params.reverbSize = 0.5 + (mood * 0.3);
    
    // Distortion: dark = subtle, light = clean
    params.distortionDrive = 0.3 * (1.0f - mood);
    
    // Note density: same for both
    params.noteDensity = 0.6;
    
    // Scale: dark = minor, light = major
    params.scale = (mood > 0.5f) ? ScaleType::Major : ScaleType::Minor;
}

void MoodMapper::mapSadHappy(float mood)
{
    // Filter cutoff: sad = warm (800Hz), happy = bright (4000Hz)
    params.filterCutoff = 800.0 + (mood * 3200.0);
    
    // Resonance: moderate for both
    params.filterResonance = 0.4;
    
    // Reverb: sad = wet (80%), happy = dry (20%)
    params.reverbMix = 0.8 - (mood * 0.6);
    params.reverbSize = 0.7 - (mood * 0.3);
    
    // Note density: sparse for sad, dense for happy
    params.noteDensity = 0.3 + (mood * 0.7);
    
    // Rhythm intensity
    params.rhythmIntensity = 0.3 + (mood * 0.7);
    
    // Scale: sad = minor, happy = major
    params.scale = (mood > 0.5f) ? ScaleType::Major : ScaleType::Minor;
    
    // Pitch variance: sad = stable, happy = playful
    params.pitchVariance = mood * 0.2;
    
    // Tempo: sad = slower, happy = faster
    params.tempo = 80.0 + (mood * 60.0);
}

void MoodMapper::mapCalmAggressive(float mood)
{
    // Filter: calm = open (2000Hz), aggressive = closed (400Hz)
    params.filterCutoff = 2000.0 - (mood * 1600.0);
    
    // Resonance: calm = low, aggressive = high
    params.filterResonance = 0.2 + (mood * 0.7);
    
    // Note density: calm = sparse (25%), aggressive = dense (100%)
    params.noteDensity = 0.25 + (mood * 0.75);
    
    // Rhythm intensity
    params.rhythmIntensity = mood;
    
    // Distortion: calm = clean, aggressive = driven
    params.distortionDrive = mood * 0.5;
    
    // Reverb: calm = wet (60%), aggressive = dry (20%)
    params.reverbMix = 0.6 - (mood * 0.4);
    
    // Tempo: calm = slow (60-90), aggressive = fast (120-160)
    params.tempo = 60.0 + (mood * 100.0);
    
    // Scale: calm = minor/dorian, aggressive = minor
    params.scale = (mood > 0.5f) ? ScaleType::Minor : ScaleType::Dorian;
}

const char* MoodMapper::getDualityLabelA(DualityType type)
{
    switch (type)
    {
        case DualityType::Dark_Light: return "Dark";
        case DualityType::Sad_Happy: return "Sad";
        case DualityType::Calm_Aggressive: return "Calm";
        default: return "A";
    }
}

const char* MoodMapper::getDualityLabelB(DualityType type)
{
    switch (type)
    {
        case DualityType::Dark_Light: return "Light";
        case DualityType::Sad_Happy: return "Happy";
        case DualityType::Calm_Aggressive: return "Aggressive";
        default: return "B";
    }
}

} // namespace mooodring
