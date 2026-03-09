/*
  ==============================================================================
    Knob.h - Modular knob component
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#pragma once

#include <juce_graphics/juce_graphics.h>

namespace mooodring {

namespace UI {

// Customizable knob styles
enum class KnobStyle
{
    Circle,
    Arc,
    LED,
    Minimal
};

/** Base styles and colors */
struct KnobColors
{
    juce::Colour background = juce::Colour(0xFF2A2A2A);
    juce::Colour track = juce::Colour(0xFF3A3A3A);
    juce::Colour fill = juce::Colour(0xFF6B6BFF);
    juce::Colour text = juce::Colour(0xFFFFFFFF);
    juce::Colour outline = juce::Colour(0xFF4A4A4A);
};

/** Modular knob component with customizable appearance */
class Knob : public juce::Component
{
public:
    Knob();
    ~Knob() override;
    
    // Component overrides
    void paint(juce::Graphics& g) override;
    void resized() override;
    
    // Value management
    void setValue(float newValue, bool sendChange = true);
    float getValue() const { return value; }
    void setRange(float min, float max);
    void setDefault(float def);
    
    // Label
    void setLabel(const juce::String& label);
    juce::String getLabel() const { return label; }
    
    // Style customization
    void setStyle(KnobStyle newStyle);
    void setColors(const KnobColors& newColors);
    void setShowValue(bool show) { showValue = show; }
    void setArcAngles(float start, float end);
    
    // Callback
    std::function<void(float)> onValueChanged;
    
    // Mouse handling
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;
    void mouseDoubleClick(const juce::MouseEvent& e) override;
    
private:
    float value = 0.5f;
    float minValue = 0.0f;
    float maxValue = 1.0f;
    float defaultValue = 0.5f;
    
    juce::String label = "Knob";
    bool showValue = true;
    
    KnobStyle style = KnobStyle::Circle;
    KnobColors colors;
    
    float arcStart = 0.75f;  // Start angle in rotations
    float arcEnd = 0.25f;    // End angle in rotations
    
    float getValueForDrag(float dragDelta);
    float getValueFromPosition(juce::Point<float> pos);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Knob)
};

} // namespace UI
} // namespace mooodring
