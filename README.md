
# Intergalactic-AX11: A Cosmic Ring Modulator

Life feels so bustling these days. When's the last time you’ve looked up in the sky and just got lost? Wondering who and what immaculate worlds are just waiting too, staring back at you. Could you imagine what you would hear if you were ever able to get there? Well, with Intergalactic, you at least have a shot. Intergalactic is a ring modulator whose sole purpose is to blast you on a new sonic adventure and help redefine what it means to be amongst the stars. You can plug in your samples and take a hypersonic trip without needing to leave your bedroom.

Send your sounds to space!

<img src="/docs/product_photos/intFIN.jpeg" alt="IAX11" width="500" />

<img src="/docs/product_photos/intUpdfrnt.jpeg" alt="IAX11" width="500" />

[intergalactic schematic](</docs/schematic + PCB/intergalactic schematic.pdf>)

[intergalactic PCB](</docs/schematic + PCB/intergalactic PCBc.pdf>)

## Technical Specifications

* **Microcontroller:** Teensy 4.1 (NXP i.MXRT1062, 32-Bit ARM Cortex-M7)
* **Audio CODEC:** SGTL5000 Audio Shield ($24\text{-bit} / 44.1\text{ kHz}$ I2S I/O)
* **Target Latency:** $< 1.5\text{ ms}$ (buffer size: 128 samples)
* **Components:** 6x Clicky Pushbuttons, 5x Potentiometers, 2x OLED Screens, 1x LED
* **I/O Options:** Dual-channel 3.5mm Stereo Jack, Line Out pads, and Class-Compliant USB Audio Interface for Ableton Live / DAW integration.

---
## Hardware Setup & Build Instructions

### Prerequisites
* [Arduino IDE](https://www.arduino.cc/en/software) with [Teensyduino add-on installed](https://www.pjrc.com/teensy/td_download.html).

### IDE Configuration
1. Connect Teensy 4.1 via Micro-USB.
2. Select **Board:** `Teensy 4.1`.
3. Select **USB Type:** `Audio` (or `Serial + MIDI + Audio`).
4. Set **CPU Speed:** `600 MHz`.
5. Compile and flash `src/main.cpp`.
---
## Hardware Controls - Knobs and Buttons
<img src="/docs/product_photos/intergalactic_diagram.png" alt="IAX11" width="500" />

| **Control**   | **Pin**    | **Hardware Type**    | **Function**                                                                           | 
|---------------|--------|------------------|------------------------------------------------------------------------------------|
| Input Select  | Pin 35 | Momentary Button | Cycles input stage: Osc 1 → USB In → Aux In → Sleep/Off (dims LED & sleeps OLEDs). |
| Osc 1 Shape   | Pin 34 | Momentary Button | Cycles waveform1 shape (Sine, Tri, Saw, Square, Pulse, S&H) & updates Screen 1.    |
| Osc 2 Shape   | Pin 33 | Momentary Button | Cycles waveform2 carrier shape & switches Screen 2 animation.                      |
| Master Bypass | Pin 32 | Momentary Button | Crossfades smoothly between processed FX and clean input.                          |
| Delay Toggle  | Pin 31 | Momentary Button | Engages/disengages the modulated delay send & feedback loop.                       |
| Filter Toggle | Pin 30 | Momentary Button | Switches between clean signal and envelope-controlled resonant filter.             |
| Osc 1 Freq   | A17 | Potentiometer    | Sweeps internal oscillator frequency (20 Hz – 2400 Hz) & Screen 1 scroll speed.    |
| Osc 2 Freq   | A16 | Potentiometer    | Sweeps ring modulator carrier frequency (20 Hz – 2400 Hz) & Screen 2 GIF speed.        |
| Gravity Drift  | A13 | Potentiometer    | Controls LFO rate (0.2–3.5 Hz) & tape-warble depth (0–5 ms) with bottom dead-zone.     |
| Filter Cutoff   | A12 | Potentiometer    | Sets base resonant filter cutoff (300 Hz – 3500 Hz), boosted dynamically.              |
| Ring Dry/Wet   | A11 | Potentiometer    | Blends clean input vs. ring-modulated signal with 1.6x makeup gain.                    |

---
## Audio Signal Architecture

<img src="/docs/product_photos/intergalactic block diagram .svg" alt="diagram" width="2000" />

---
## Watch and hear how it works!
[![Static Badge](https://img.shields.io/badge/youtube-intergalactic%20demo-red?style=plastic&label=youtube&link=https%3A%2F%2Fwww.youtube.com%2Fwatch%3Fv%3DbGWZWSRlrk8)
](https://www.youtube.com/watch?v=bGWZWSRlrk8)

[![Static Badge](https://img.shields.io/badge/soundcloud%20-%20intergalactic%20example%20-%20rgba?style=plastic&labelColor=orange&color=purple)](https://soundcloud.com/chibeetz/intergalactic-baby)

