---
type: project
tags: [mood-ring, product, vst, emotional-synth, sequencer]
related: [[ideation-2]], [[sound-design-expressive-power]]
date: 2026-02-27
status: concept
---

# MOOD RING
**Emotional Synthesizer**

---

## The Concept

A self-contained VST instrument where you don't play notes — you play **mood**.

Built-in sequencer, scales, timbres, and tempo all mapped to an emotional slider. Pick a duality, slide between states, and the music follows.

---

## Core Interface

### Controls

| Control | Function |
|---------|----------|
| **Duality Selector** | Choose emotional axis (Dark/Light, Sad/Happy, Calm/Aggressive, etc.) |
| **Mood Slider** | Slide between the two poles — controls everything |
| **Tempo** | BPM control for built-in sequencer |
| **Scales** | Select musical scale (minor, major, pentatonic, etc.) |
| **Timbre** | Tone control (optional secondary knob) |

### How It Works

1. Select a **duality** (emotional axis)
2. Slide the **mood fader** — this controls:
   - Note selection from scale
   - Timbre (filter cutoff, waveforms)
   - Rhythm intensity (note density)
   - Effects (reverb amount, distortion)
3. **Sequencer plays** — no keyboard/MIDI required
4. Adjust **tempo** to taste

---

## Duality Options

| Axis | Pole A | Pole B |
|------|--------|--------|
| **Dark/Light** | Gloomy, minor, reverb | Bright, major, clarity |
| **Sad/Happy** | Slower, minor, ache | Upbeat, major, joy |
| **Calm/Aggressive** | Sparse, ambient, long tails | Intense, distorted, rhythm |
| **Warm/Cold** | Analog warmth, saturation | Digital crisp, clean |
| **Mechanical/Organic** | Precise, robotic | Wobbly, imperfect, human |

---

## Technical Approach

### Synthesis
- Subtractive synthesis (oscillators → filter → amp)
- Multiple waveforms (saw, square, sine, noise)
- Filter with resonance tied to mood

### Sequencer
- Algorithmic pattern generator
- Probability/mutation per step
- Note selection based on scale + mood position
- Clock sync to tempo

### Effects (tied to mood)
- Reverb (short → long)
- Saturation/distortion (clean → saturated)
- Delay (sparse → dense)

### No Samples Required
- All synthesis, all the time
- Small file size
- Instant loading

---

## Differentiation

| Product | MOOD RING Advantage |
|---------|-------------------|
| **Toska** (samples) | Built-in sequencer, generative |
| **MOOD MKII** (hardware) | VST software, scales, keyboard optional |
| **NIN interactive** | Full instrument with sound generation |
| **Generic synths** | Play mood, not notes |

---

## Target Users

- **Producers** who need quick vibe/atmospheres
- **Live performers** wanting instant mood changes
- **Beginners** who want musical results without music theory
- **Sound designers** needing emotional textures fast

---

## Name

**MOOD RING** — Simple, memorable, evocative of the color-shifting nature of emotion.

Alternative: **DUAL**, **AXIS**, **TENSION**

---

## Next Steps

1. Build prototype UI mockup
2. Define all duality pairs and their parameter mappings
3. Develop core synth + sequencer engine
4. Test with users — does sliding feel musical?
5. Iterate on timbres and scales

---

## References
- [[sound-design-expressive-power]] — Emotional sound principles
- [[ideation-2]] — Original product ideas
