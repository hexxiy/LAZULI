---
type: research
tags: [audio, synthesis, DDSP, neural-audio, RAVE, physical-modeling, granular, research]
related: [[binaural]], [[ideation]], [[2026-02-27-social-media-trends]]
date: 2026-02-27
---

# Audio Synthesis & Processing Research
**Date:** 2026-02-27

## Overview
Research into current trends in audio synthesis, processing, and new techniques from academic papers and industry sources.

---

## 1. Differentiable Digital Signal Processing (DDSP)

**Key Papers:**
- "Neural Proxies for Sound Synthesizers" (arXiv 2025) - Learning perceptually informed preset representations
- "Lightweight Implicit Neural Network for Binaural Audio Synthesis" (arXiv 2025)
- "Learning Control of Neural Sound Effects Synthesis from Physically Inspired Models" (QMUL 2025)
- "DDSP-Piano: Neural Sound Synthesizer Informed by Instrument Knowledge" (JAES 2025)

**Summary:** DDSP combines classical DSP components (oscillators, filters, reverb) with deep learning. Allows high-quality timbre transfer with as little as 10 minutes of training data. Enables interpretable, controllable neural audio synthesis.

---

## 2. Neural Audio Synthesis Models

**RAVE (Realtime Audio Variational AutoEncoder)**
- Developed by IRCAM
- Fast, high-quality neural audio synthesis
- Real-time timbre transfer and generation
- Available as VST plugin (RAVE VST)
- Pre-trained models available on HuggingFace (Tangible Music Lab)
- Optimized for resource-constrained environments (Raspberry Pi)

**AFTER (Audio Features Transfer and Exploration in Real-time)**
- Diffusion-based model
- Precise control over timbre and structure
- Available via Neural Analog cloud platform

**Ravetable (ISMIR 2025)**
- Neural latent wavetable synthesis
- Combines latent variables with wavetable synthesis operations
- Max4Live implementation available

---

## 3. Physical Modeling Synthesis

**Recent Developments:**
- **Tetrad synth** (Physical Audio 2025) - Combines physical modeling with granular synthesis, four oscillators through quad AM processor and plate resonators
- **HALICA** (2025) - Physics-driven granular synthesizer with real-time processing and hand-gesture modulation
- **NESS Project** (IEEE 2025) - Comprehensive physical modeling algorithms

**Research Focus:**
- Editorial on "Sound Synthesis through Physical Modeling" (Frontiers 2025)
- Hybrid approaches combining physical modeling with machine learning
- Psychoacoustics comparing granular vs physical modeling for unease (2025)

---

## 4. Granular Synthesis

**Tools & Plugins:**
- **Audio Damage Descent** (2026) - Granular delay/reverb, transforms audio into evolving textures with randomizer
- **Dawesome LOVE 2** (2026) - Shimmering granular multi-FX plugin
- **MegaMod** (Sync Audio 2026) - Modulation plugin for granular design

**Techniques:**
- Physics-driven granular synthesis
- Grain parameter randomization (pitch, pan, position, amp, duration)
- Real-time audio texture generation

---

## 5. AI Music Generation 2026

**Industry Trends:**
- Text-to-music models for content creators
- Democratization of audio production
- AI replacing traditional methods requiring years of training
- Tools: AI Music Generator platforms, generative AI audio models

**Research:**
- MEMA: Multimodal Aesthetic Evaluation of Music in Visual Contexts (MDPI 2026)
- Score-informed music editing using DDSP mixture models (ISMIR 2025)

---

## 6. Generative Latent Spaces

**DAFx 2025 Paper:**
- VAE-based frameworks for audio texture synthesis
- DSP-inspired vs data-driven approaches
- Fine-grained temporal control
- Evaluation across environmental sound datasets

---

## 7. Eurorack Modular Synthesis Trends 2025-2026

**Major Events:**
- **Superbooth 2025** (Berlin) - Primary Eurorack trade show with major announcements
- Market showing resilience despite economic headwinds and component shortages

**Key Trends:**
- **Hybrid systems** bridging hardware and software
- **DIY accessibility** - More affordable, beginner-friendly options
- **Polyphonic ecosystems** - New polyphonic module releases
- **Cult classic reissues** alongside entirely new designs

**Notable Modules 2025:**

| Module | Manufacturer | Description |
|--------|---------------|-------------|
| Oradea | XAOC Devices | Analog quad resonator with four bandpass filters, high resonance for "pinging" |
| Arad | XAOC Devices | Expander for Oradea channel control |
| 155 Compact | Doepfer | Mini analog sequencer, 8-step, ratcheting, preset storage |
| A149-3 | Doepfer | Buchla-inspired modulation module |
| Patterns | Patching Panda | 4-channel, 8-speed trigger sequencer, 64 steps per channel, probability, swing |
| Collide 4 | Hainbach + Joranalogue | Quadrature spectral computer using lock-in amplifiers (physics lab tech) |
| Spotykach | Synthux Academy | Dual looper with real/slice/drift modes, granular synthesis |
| Bela Trails | synthanatomy | 4-track 2D touch controller with polyrhythms |
| Oneiroi Pods | Befaco | Microphone/external gear/MIDI interface pods |

**Format Developments:**
- **1U modules** - Growing ecosystem for Intelljel-compatible 1U format
- **Gigging with modular** - Rise of EMOM (Electronic Music Open Mic) gatherings

**Market Insights:**
- Despite challenges, module creators responding with inventiveness
- New makers still entering with circuit reproductions and variations
- Evolution toward more experimental and innovative designs

---

## Key Takeaways

1. **Hybrid approaches** combining classical DSP with neural networks are dominant
2. **Real-time capability** is a major focus - RAVE, DDSP, AFTER all emphasize low latency
3. **Physical modeling + ML** integration is advancing rapidly
4. **Accessibility** - No-code platforms (Neural Analog) making neural audio synthesis available to non-programmers
5. **Plugin ecosystem** - Neural synthesizers now available as VST/AU plugins
6. **Eurorack innovation** - Superbooth driving new module designs, hybrid analog/digital, touch controllers
7. **Format fragmentation** - 1U, polyphonic modules expanding Eurorack capabilities

---

## Resources

- arXiv: Audio synthesis papers (search: cs.SD, eess.AS)
- ISMIR 2025 proceedings
- DAFx 2025 (Digital Audio Effects)
- Frontiers in Signal Processing - Audio and Acoustic Signal Processing
- IRCAM Forum / acids-ircam
- Google Magenta DDSP
