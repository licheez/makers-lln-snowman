# MakersLLN — Olaf

## Development

- Change only one parameter at a time.
- Use actual measurements from the Arduino serial port.
- Keep diagnostic output minimal and educational sketches simple and readable.
- Record each experiment, its results and its validation status in `JOURNAL.md`.
- Wait for Pierre’s explicit physical validation before proceeding to the next step.
  Compilation and simulation alone cannot validate a physical experiment.

## Versioning

- Keep experimental sketches in `poc/` and educational sketches in `sketches/`.
- Start each experiment at V0. For every revision, create the next version
  (V1, V2, V3, …) and keep the base name unchanged.
- Never overwrite or rename an earlier experimental version.
- Use the same base name and version for the ZIP archive, sketch directory
  and .ino file.
