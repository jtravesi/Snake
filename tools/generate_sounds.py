#!/usr/bin/env python3
"""Generates Snake's sound effects: short square-wave tones in the style of
1970s arcade games. Uses only the standard library.

Run from the repository root:  python3 tools/generate_sounds.py
"""
import math
import struct
import wave
from pathlib import Path

RATE = 22050
VOLUME = 0.3
FADE = 0.004  # seconds of fade in/out, avoids clicks

# Each sound is a list of (start frequency, end frequency, duration) notes
# played one after another. A note whose frequencies differ slides between
# them.
SOUNDS = {
    "grow.wav": [(523.3, 523.3, 0.04),       # food eaten: quick rising blip
                 (784.0, 784.0, 0.06)],
    "death.wav": [(440.0, 110.0, 0.6)],      # game over: falling slide
}


def square_note(start: float, end: float, duration: float) -> bytes:
    total = int(RATE * duration)
    fade = int(RATE * FADE)
    samples = bytearray()
    phase = 0.0
    for i in range(total):
        freq = start + (end - start) * i / total
        phase += freq / RATE
        level = VOLUME if phase % 1.0 < 0.5 else -VOLUME
        envelope = min(1.0, i / fade, (total - i) / fade)
        samples += struct.pack("<h", int(level * envelope * 32767))
    return bytes(samples)


def main() -> None:
    out = Path(__file__).resolve().parent.parent / "Resources" / "Audio"
    out.mkdir(parents=True, exist_ok=True)
    for name, notes in SOUNDS.items():
        with wave.open(str(out / name), "wb") as w:
            w.setnchannels(1)
            w.setsampwidth(2)
            w.setframerate(RATE)
            w.writeframes(b"".join(square_note(*note) for note in notes))
        print(f"wrote {out / name}")


if __name__ == "__main__":
    main()
