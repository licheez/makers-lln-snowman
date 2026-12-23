# MakersLLN — Olaf

Arduino educational project for the MakersLLN Christmas 2026 camp.

Olaf is an interactive snowman featuring ultrasonic distance sensing, music playback and sound-reactive LEDs.

## Hardware

- Arduino Nano (ATmega328P)
- MAX4466 microphone
- Analog RC low-pass and high-pass filters
- HC-SR04 ultrasonic sensor
- Passive buzzer
- Three LEDs

| Pin | Function |
|---|---|
| A0 | Raw microphone signal |
| A1 | Low-pass filter — bass |
| A2 | High-pass filter — treble |
| D5 | Red LED — bass |
| D6 | Green LED — midrange |
| D9 | Blue LED — treble |
| D10 | Buzzer |
| D2 / D4 | Ultrasonic trigger / echo |
| D3 | Music mute |

## Current priority

Validate analog sound filtering experimentally:

1. Bass detection.
2. Treble detection.
3. Midrange estimation.
4. Integration of all three frequency bands.

## Development rules

- Change only one thing at a time.
- Use actual Arduino serial measurements.
- Keep diagnostic output minimal.
- Obtain explicit physical validation from Pierre before proceeding to the next step.
- Never consider compilation or simulation sufficient for physical validation.
- Keep the educational sketches simple and readable.
- Record experiments, results and validation status in `JOURNAL.md`.

## Versioning

Start each new experiment at V0. Increment the version number for every revision without changing the base name.

Never overwrite or rename previous experimental versions.

The ZIP archive, sketch directory and `.ino` file must have matching names.

## Repository structure

- `poc/` — experimental sketches.
- `sketches/` — educational sketches.
- `JOURNAL.md` — experimental results and validation history.
- `AGENTS.md` — instructions for coding agents.

Maintained by MakersLLN — https
