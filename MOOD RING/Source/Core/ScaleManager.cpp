/*
  ==============================================================================
    ScaleManager.cpp - Musical scale implementation
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#include "ScaleManager.h"

namespace mooodring {

ScaleManager::ScaleManager()
{
    initializeScales();
}

void ScaleManager::initializeScales()
{
    // Minor (Natural)
    scaleIntervals[ScaleType::Minor] = {0, 2, 3, 5, 7, 8, 10};
    
    // Major
    scaleIntervals[ScaleType::Major] = {0, 2, 4, 5, 7, 9, 11};
    
    // Pentatonic Minor
    scaleIntervals[ScaleType::PentatonicMinor] = {0, 3, 5, 7, 10};
    
    // Pentatonic Major
    scaleIntervals[ScaleType::PentatonicMajor] = {0, 2, 4, 7, 9};
    
    // Blues
    scaleIntervals[ScaleType::Blues] = {0, 3, 5, 6, 7, 10};
    
    // Dorian (minor with raised 6th)
    scaleIntervals[ScaleType::Dorian] = {0, 2, 3, 5, 7, 9, 10};
    
    // Phrygian (minor with flat 2nd)
    scaleIntervals[ScaleType::Phrygian] = {0, 1, 3, 5, 7, 8, 10};
    
    // Mixolydian (major with flat 7th)
    scaleIntervals[ScaleType::Mixolydian] = {0, 2, 4, 5, 7, 9, 10};
}

double ScaleManager::getNoteFrequency(ScaleType scale, int rootNote, int degree, double octaveOffset)
{
    auto it = scaleIntervals.find(scale);
    if (it == scaleIntervals.end()) return 440.0;
    
    const auto& intervals = it->second;
    if (intervals.empty()) return 440.0;
    
    // Calculate octave and degree within scale
    int octave = static_cast<int>(degree / intervals.size());
    int degreeInScale = degree % intervals.size();
    
    // Add octave offset
    octave += static_cast<int>(octaveOffset);
    
    // Get semitone offset from root
    int semitoneOffset = intervals[degreeInScale] + (octave * 12);
    
    // Calculate MIDI note and frequency
    int midiNote = rootNote + semitoneOffset;
    double a4 = 440.0;
    double frequency = a4 * std::pow(2.0, (midiNote - 69) / 12.0);
    
    return frequency;
}

juce::Array<int> ScaleManager::getScaleNotes(ScaleType scale, int rootNote)
{
    juce::Array<int> notes;
    auto it = scaleIntervals.find(scale);
    if (it == scaleIntervals.end()) return notes;
    
    for (int interval : it->second)
    {
        notes.add(rootNote + interval);
    }
    
    return notes;
}

juce::String ScaleManager::getScaleName(ScaleType scale) const
{
    switch (scale)
    {
        case ScaleType::Minor: return "Minor";
        case ScaleType::Major: return "Major";
        case ScaleType::PentatonicMinor: return "Pentatonic Minor";
        case ScaleType::PentatonicMajor: return "Pentatonic Major";
        case ScaleType::Blues: return "Blues";
        case ScaleType::Dorian: return "Dorian";
        case ScaleType::Phrygian: return "Phrygian";
        case ScaleType::Mixolydian: return "Mixolydian";
        default: return "Unknown";
    }
}

juce::Array<juce::String> ScaleManager::getAllScaleNames() const
{
    juce::Array<juce::String> names;
    for (int i = 0; i < 8; ++i)
    {
        names.add(getScaleName(static_cast<ScaleType>(i)));
    }
    return names;
}

int ScaleManager::getRandomNoteFromScale(ScaleType scale, int rootNote)
{
    auto notes = getScaleNotes(scale, rootNote);
    if (notes.isEmpty()) return rootNote;
    
    int randomIndex = rand() % notes.size();
    return notes[randomIndex];
}

ScaleType ScaleManager::getScaleForMood(float moodValue, ScaleType baseScale)
{
    // Map mood to scale selection
    // 0 = darker/more minor, 1 = brighter/more major
    if (moodValue < 0.3f) return ScaleType::Minor;
    if (moodValue < 0.5f) return ScaleType::Dorian;
    if (moodValue < 0.7f) return ScaleType::Major;
    return ScaleType::Mixolydian;
}

} // namespace mooodring
