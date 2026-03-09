/*
  ==============================================================================
    ScaleManager.h - Musical scale system
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include <juce_core/juce_core.h>

namespace mooodring {

enum class ScaleType
{
    Minor,
    Major,
    PentatonicMinor,
    PentatonicMajor,
    Blues,
    Dorian,
    Phrygian,
    Mixolydian
};

struct ScaleManager
{
    ScaleManager();
    
    // Get note frequency from scale degree
    double getNoteFrequency(ScaleType scale, int rootNote, int degree, double octaveOffset = 0.0);
    
    // Get all notes in scale
    juce::Array<int> getScaleNotes(ScaleType scale, int rootNote);
    
    // Scale info
    juce::String getScaleName(ScaleType scale) const;
    juce::Array<juce::String> getAllScaleNames() const;
    
    // Get random note from scale
    int getRandomNoteFromScale(ScaleType scale, int rootNote);
    
    // Mood-based scale selection
    ScaleType getScaleForMood(float moodValue, ScaleType baseScale);
    
private:
    // Intervals for each scale type (semitones from root)
    std::map<ScaleType, std::vector<int>> scaleIntervals;
    
    void initializeScales();
};

} // namespace mooodring
