/*
  ==============================================================================
    MoodRingComponent.h - Main mood UI component
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include "Knob.h"
#include <juce_gui_basics/juce_gui_basics.h>

namespace mooodring {

namespace UI {

/** Mood slider for duality control */
class MoodSlider : public juce::Component
{
public:
    MoodSlider();
    ~MoodSlider() override;
    
    void paint(juce::Graphics& g) override;
    void resized() override;
    
    void setValue(float newValue);
    float getValue() const { return value; }
    
    void setLabels(juce::String left, juce::String right);
    void setGradientColors(juce::Colour left, juce::Colour right);
    
    std::function<void(float)> onValueChanged;

private:
    float value = 0.5f;
    juce::String leftLabel = "A";
    juce::String rightLabel = "B";
    juce::Colour leftColor = juce::Colour(0xFF2A2A5A);
    juce::Colour rightColor = juce::Colour(0xFF5A2A2A);
    
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MoodSlider)
};

/** Play/Stop button */
class PlayButton : public juce::Component
{
public:
    PlayButton();
    ~PlayButton() override;
    
    void paint(juce::Graphics& g) override;
    void resized() override;
    
    void setPlaying(bool playing);
    bool isPlaying() const { return playing; }
    
    std::function<void(bool)> onPlayStateChanged;

private:
    bool playing = false;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayButton)
};

/** Scale selector dropdown */
class ScaleSelector : public juce::ComboBox
{
public:
    ScaleSelector();
    ~ScaleSelector() override;
    
    enum class Scale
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
    
    void setScale(Scale s);
    Scale getScale() const;
    
private:
    Scale currentScale = Scale::Minor;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ScaleSelector)
};

/** Tempo control with tap tempo */
class TempoControl : public juce::Component
{
public:
    TempoControl();
    ~TempoControl() override;
    
    void paint(juce::Graphics& g) override;
    void resized() override;
    
    void setTempo(double bpm);
    double getTempo() const { return tempo; }
    
    std::function<void(double)> onTempoChanged;
    
private:
    double tempo = 120.0;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TempoControl)
};

/** Main MOOD RING interface panel */
class MoodRingComponent : public juce::Component
{
public:
    MoodRingComponent();
    ~MoodRingComponent() override;
    
    void paint(juce::Graphics& g) override;
    void resized() override;
    
    // Component accessors
    MoodSlider* getMoodSlider() { return moodSlider.get(); }
    PlayButton* getPlayButton() { return playButton.get(); }
    ScaleSelector* getScaleSelector() { return scaleSelector.get(); }
    TempoControl* getTempoControl() { return tempoControl.get(); }
    
    // Get current values
    float getMoodValue() const { return moodSlider->getValue(); }
    bool isPlaying() const { return playButton->isPlaying(); }
    ScaleSelector::Scale getScale() const { return scaleSelector->getScale(); }
    double getTempo() const { return tempoControl->getTempo(); }

private:
    std::unique_ptr<MoodSlider> moodSlider;
    std::unique_ptr<PlayButton> playButton;
    std::unique_ptr<ScaleSelector> scaleSelector;
    std::unique_ptr<TempoControl> tempoControl;
    
    // Knobs for additional controls
    std::vector<std::unique_ptr<Knob>> knobs;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MoodRingComponent)
};

} // namespace UI
} // namespace mooodring
