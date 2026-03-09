/*
  ==============================================================================
    Knob.cpp - Modular knob implementation
    MOOD RING - Emotional Synthesizer
  ==============================================================================
*/

#include "Knob.h"

namespace mooodring {

namespace UI {

Knob::Knob()
{
    setSize(60, 80);
}

Knob::~Knob()
{
}

void Knob::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds();
    auto knobArea = bounds.removeFromTop(bounds.getWidth());
    
    // Draw label
    if (!label.isEmpty())
    {
        g.setColour(colors.text);
        g.setFont(10.0f);
        g.drawFittedText(label, bounds, juce::Justification::centred, 1);
    }
    
    // Draw knob based on style
    float normalizedValue = (value - minValue) / (maxValue - minValue);
    
    switch (style)
    {
        case KnobStyle::Circle:
        {
            // Background circle
            g.setColour(colors.background);
            g.fillEllipse(knobArea.reduced(4));
            
            // Value arc
            auto arcRect = knobArea.reduced(6).toFloat();
            float startAngle = 0.75f;
            float endAngle = startAngle + (normalizedValue * 1.5f);
            
            g.setColour(colors.fill);
            gdrawArc(arcRect, startAngle * 360.0f, (endAngle - startAngle) * 360.0f, true, 4.0f);
            
            // Center dot
            g.setColour(colors.fill);
            auto center = knobArea.getCentre();
            g.fillEllipse(juce::Rectangle<float>(center.x - 3, center.y - 3, 6, 6));
            break;
        }
        
        case KnobStyle::Arc:
        {
            auto arcRect = knobArea.reduced(4).toFloat();
            
            // Track
            g.setColour(colors.track);
            gdrawArc(arcRect, 135.0f, 270.0f, false, 2.0f);
            
            // Fill
            float sweep = normalizedValue * 270.0f;
            g.setColour(colors.fill);
            gdrawArc(arcRect, 135.0f, sweep, false, 4.0f);
            break;
        }
        
        case KnobStyle::LED:
        {
            g.setColour(colors.background);
            g.fillEllipse(knobArea.reduced(2).toFloat());
            
            // LED indicator
            g.setColour(colors.fill);
            auto ledArea = knobArea.reduced(10);
            auto normalizedSize = (float)(normalizedValue * 0.8 + 0.2);
            ledArea = ledArea.withSizeKeepingCentre(
                ledArea.getWidth() * normalizedSize,
                ledArea.getHeight() * normalizedSize
            );
            g.fillEllipse(ledArea.toFloat());
            break;
        }
        
        case KnobStyle::Minimal:
        default:
        {
            auto center = knobArea.getCentre();
            auto radius = knobArea.getWidth() / 2.0f - 4;
            
            // Track
            g.setColour(colors.track);
            g.drawEllipse(center.x - radius, center.y - radius, radius * 2, radius * 2, 2.0f);
            
            // Value indicator line
            float angle = 0.75f + (normalizedValue * 1.5f);
            angle *= 2.0f * 3.14159f;
            auto endX = center.x + std::cos(angle) * (radius - 2);
            auto endY = center.y + std::sin(angle) * (radius - 2);
            
            g.setColour(colors.fill);
            g.drawLine(center.x, center.y, endX, endY, 3.0f);
            break;
        }
    }
    
    // Draw value
    if (showValue)
    {
        g.setColour(colors.text);
        g.setFont(9.0f);
        auto valueText = juce::String(value, 2);
        g.drawFittedText(valueText, bounds, juce::Justification::centred, 1);
    }
}

void Knob::resized()
{
    // Size is handled by parent or explicit setSize
}

void Knob::setValue(float newValue, bool sendChange)
{
    newValue = juce::jlimit(minValue, maxValue, newValue);
    if (value != newValue)
    {
        value = newValue;
        repaint();
        if (sendChange && onValueChanged)
            onValueChanged(value);
    }
}

void Knob::setRange(float min, float max)
{
    minValue = min;
    maxValue = max;
    value = juce::jlimit(minValue, maxValue, value);
    repaint();
}

void Knob::setDefault(float def)
{
    defaultValue = juce::jlimit(minValue, maxValue, def);
}

void Knob::setLabel(const juce::String& newLabel)
{
    label = newLabel;
    repaint();
}

void Knob::setStyle(KnobStyle newStyle)
{
    style = newStyle;
    repaint();
}

void Knob::setColors(const KnobColors& newColors)
{
    colors = newColors;
    repaint();
}

void Knob::setArcAngles(float start, float end)
{
    arcStart = start;
    arcEnd = end;
    repaint();
}

void Knob::mouseDown(const juce::MouseEvent& e)
{
    // Start drag
}

void Knob::mouseDrag(const juce::MouseEvent& e)
{
    auto delta = -e.getDistanceFromDragStartY();
    auto newValue = value + (delta * 0.01f * (maxValue - minValue));
    setValue(newValue);
}

void Knob::mouseDoubleClick(const juce::MouseEvent& e)
{
    setValue(defaultValue, true);
}

float Knob::getValueForDrag(float dragDelta)
{
    return value + (dragDelta * 0.01f * (maxValue - minValue));
}

float Knob::getValueFromPosition(juce::Point<float> pos)
{
    auto center = getLocalBounds().getCentre().toFloat();
    auto angle = std::atan2(pos.y - center.y, pos.x - center.x);
    return juce::jmap(angle, -3.14159f, 3.14159f, minValue, maxValue);
}

} // namespace UI
} // namespace mooodring
