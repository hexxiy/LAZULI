---
type: project
tags: [ideation, product, emotional-synth, vst, differentiation]
related: [[ideation-2]], [[sound-design-expressive-power]]
date: 2026-02-27
---

# Emotional Sound Palette Generator - Deep Dive
**Exploring the concept vs. existing products**

---

## You're Right - Similar Products Exist

The user noted they've seen instruments like this. Let me map what's already in the space:

## Existing Products

| Product | Type | Controls | Approach |
|---------|------|----------|----------|
| **Toska** (Noon Instruments) | Kontakt library | Warmth, Strength, Width, Wash | Sample-based |
| **MOOD MKII** (Chase Bliss) | Hardware pedal | Blend, Freeze, Size, Speed | Effects/processing |
| **Mood** (iOS) | App | Preset-based moods | Synth engine |
| **Heartbreaker Synth** | VST | Character, Drive | Pre-made presets |
| **Waves OneKnob** | Plugins | Single knob each | Effect processing |

### Nine Inch Nails Interactive Experience
*(User reference: Trent Reznor / NIN website)*

An interactive experience on the Nine Inch Nails website (around the Year Zero era, ~2007) featured:
- Emotions divided into **dualities** (pairs of opposites)
- A **slider** to move between both emotional poles
- Simple, intuitive interaction: drag to traverse the emotional space

This is the simplest possible UI: one axis between two emotional states. Very influential concept for mood-based instruments.

---

## What These Products Have in Common
- Pre-made samples or presets
- Static "character" controls
- Mostly sample-based or analog-style synthesis
- Limited real-time generative capability

---

## Our Differentiation Opportunities

### 1. Neural Synthesis Engine
Instead of samples, use [[2026-02-27-audio-research]] DDSP/RAVE-style neural synthesis:
- Real-time timbre generation based on parameters
- No sample library - everything generated
- Endless variations on any "mood"
- Smaller file size, more flexible

## The Simplified Concept - No Neural Required

Skip the DDSP/RAVE complexity. Make it a complete, self-contained instrument:

### Core Features

| Parameter | Description |
|-----------|-------------|
| **Sequencer** | Built-in pattern sequencer (not external) |
| **Timbre** | Tone control (dark → bright, harsh → smooth) |
| **Tempo** | Built-in BPM control |
| **Scales** | Selectable musical scales |
| **Mood/Duality** | Slider between emotional poles |

### How It Works

1. **Pick your duality axis** (e.g., Dark ↔ Light, Sad ↔ Happy, Calm ↔ Aggressive)
2. **Slide to set the mood** — this affects:
   - Note selection (scale degrees)
   - Timbre (filter, waveforms)
   - Rhythm (pattern intensity, note density)
   - Effects (reverb, distortion)
3. **Sequencer plays** — no need for external MIDI/notes
4. **Adjust tempo** — sequencer speed

### Under the Hood (Simple, Not Neural)

- Standard subtractive synthesis
- Algorithmic sequencer with probability/mutation
- Filter/LFO modulation tied to mood slider
- No AI, no samples, no training data

### Target Users
- Producers who want quick ideas
- Live performers needing instant atmosphere
- Beginners who want musical results immediately

---

## Differentiation vs. Competition

| Product | Our Advantage |
|---------|--------------|
| **Toska** | Built-in sequencer, no samples needed |
| **MOOD MKII** | Software (VST), simpler workflow |
| **NIN experience** | Full instrument with scales/sequencer |
| **Generic synths** | Emotional abstraction - play "mood" not notes |

---

## Product Name Ideas
- **Moodgrid**
- **Emotion Engine**
- **Dual**
- **Axis**
- **Tension**
- **Pulse**

### 3. CV/Modular Integration
- Eurorack version with CV inputs for the mood parameters
- Voltage control over emotional state
- Combine with physical controllers (knobs, joysticks)

### 4. Cymatic-Inspired Visual Feedback
- Real-time visualization of the "mood"
- The visual matches the emotional parameter
- Creates a feedback loop: see the mood, hear the mood

### 5. Live Performance Focus
- Instant response to playing style
- Detects playing dynamics and matches emotional state
- "Plays back" emotional curve based on performance

---

## Simplified Spec Concept

### "Mood Engine" VST

**UI:** 2-4 knobs, minimal

**Core Knobs:**
1. **Mood** (X-axis) — Sad ↔ Happy ↔ Intense ↔ Dark
2. **Texture** (Y-axis) — Warm ↔ Cold ↔ Bright
3. **Motion** — Static ↔ Evolving
4. **Grain** — Smooth ↔ Gritty

**Under the hood (AI):**
- Neural oscillator bank
- Filter sweeps tied to mood
- Reverb/delay complexity tied to motion
- Harmonic content shifts with texture

**Differentiation:** Pure synthesis, not samples. Real-time generation. Super lightweight.

---

## Alternative: Eurorack Module Version

**Format:** 8-12HP Eurorack module

**Inputs:**
- CV input for Mood (0-5V)
- CV input for Texture
- Audio input (process external sounds)

**Outputs:**
- Stereo audio output
- CV output (for linking to other modules)

**Unique:** Process external audio through the emotional engine!

---

## The Question

Is there room for another "emotional synth" in the market? 
- If we match existing products → no
- If we differentiate (neural synthesis, extreme simplicity) → possibly yes

---

## Next Steps

1. **User feedback needed:** What's missing from Toska/MOOD that you'd want?
2. **Technical exploration:** Test DDSP/neural approaches for real-time parameter morphing
3. **Simplify even more:** Could this be ONE knob?

---

## Related
- [[ideation-2]] - Original product ideas
- [[sound-design-expressive-power]] - Emotional sound principles
- [[cymatics-hans-jenny]] - Visualization concept
- [[2026-02-27-audio-research]] - Neural audio tech
