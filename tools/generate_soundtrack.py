#!/usr/bin/env python3
"""
Generates a full 44.1 kHz 16-bit Stereo Multi-Instrument Soundtrack (WAV)
for TADC 8-Bit Chronicles (loaded at runtime via SDL2_mixer).
Produces 6 rich stereo tracks (~60s each, ~60 MB total uncompressed WAV).
"""
import math
import os
import struct
import sys
import wave

SAMPLE_RATE = 44100


def synth_track(path: str, lead_notes, bass_notes, bpm: float, duration_sec: float,
                bright: bool = True, spooky: bool = False) -> None:
    os.makedirs(os.path.dirname(path), exist_ok=True)
    total_frames = int(SAMPLE_RATE * duration_sec)
    step_sec = 60.0 / bpm / 2.0  # eighth notes

    buf = bytearray(total_frames * 4)
    lead_phase = 0.0
    harm_phase = 0.0
    bass_phase = 0.0
    arp_phase = 0.0

    n_lead = len(lead_notes)
    n_bass = len(bass_notes)
    two_pi = 2.0 * math.pi
    inv_sr = 1.0 / SAMPLE_RATE

    for i in range(total_frames):
        t = i * inv_sr
        step = int(t / step_sec)
        sub_t = (t % step_sec) / step_sec

        lf = lead_notes[step % n_lead]
        bf = bass_notes[step % n_bass]
        env = max(0.0, 1.0 - sub_t * 0.72)

        # Lead pulse/saw hybrid with subtle vibrato
        lead_s = 0.0
        harm_s = 0.0
        if lf > 1.0:
            vib = 1.0 + 0.004 * math.sin(two_pi * 5.5 * t)
            lead_phase = (lead_phase + lf * vib * inv_sr) % 1.0
            harm_phase = (harm_phase + lf * (1.5 if bright else 1.25) * inv_sr) % 1.0
            duty = 0.25 if bright else 0.5
            lead_s = (1.0 if lead_phase < duty else -1.0) * 0.24 * env
            harm_s = math.sin(two_pi * harm_phase) * 0.14 * env

        # Warm triangle + sub-sine bass
        bass_phase = (bass_phase + bf * inv_sr) % 1.0
        tri = 4.0 * abs(bass_phase - 0.5) - 1.0
        bass_s = (tri * 0.22 + math.sin(two_pi * bass_phase) * 0.18) * (0.65 + 0.35 * env)

        # Fast chiptune arpeggio shimmer
        arp_mult = (1.0, 1.25, 1.5, 2.0)[(step * 2 + (1 if sub_t > 0.5 else 0)) % 4]
        arp_f = bf * 2.0 * arp_mult
        arp_phase = (arp_phase + arp_f * inv_sr) % 1.0
        arp_s = (1.0 if arp_phase < 0.35 else -1.0) * (0.07 if not spooky else 0.05) * (1.0 - sub_t)

        # Kick + hi-hat percussion pulse
        perc = 0.0
        if step % 4 == 0 and sub_t < 0.25:
            kf = 120.0 * (1.0 - sub_t * 3.0)
            perc += math.sin(two_pi * max(35.0, kf) * sub_t) * 0.22 * (1.0 - sub_t * 4.0)

        # Stereo widening pan
        pan_l = 0.62 + 0.25 * math.sin(two_pi * 0.35 * t)
        pan_r = 0.62 - 0.25 * math.sin(two_pi * 0.35 * t)

        left = max(-0.95, min(0.95, lead_s * pan_l + harm_s * 0.7 + bass_s + arp_s * 0.8 + perc))
        right = max(-0.95, min(0.95, lead_s * pan_r + harm_s * 0.9 + bass_s + arp_s * 1.1 + perc))

        struct.pack_into("<hh", buf, i * 4, int(left * 32767), int(right * 32767))

    with wave.open(path, "wb") as wf:
        wf.setnchannels(2)
        wf.setsampwidth(2)
        wf.setframerate(SAMPLE_RATE)
        wf.writeframes(buf)


def main() -> None:
    out_dir = sys.argv[1] if len(sys.argv) > 1 else "assets/music"
    tracks = [
        ("overworld_tent.wav",
         [523.25, 659.25, 783.99, 659.25, 587.33, 698.46, 880.00, 698.46,
          523.25, 659.25, 783.99, 987.77, 1046.5, 783.99, 659.25, 0.0],
         [130.81, 196.00, 130.81, 196.00, 146.83, 220.00, 146.83, 220.00,
          130.81, 196.00, 196.00, 246.94, 130.81, 196.00, 130.81, 196.00],
         142.0, 56.0, True, False),
        ("hallway_mystery.wav",
         [329.63, 0.0, 392.00, 369.99, 329.63, 0.0, 293.66, 0.0,
          311.13, 0.0, 369.99, 329.63, 246.94, 0.0, 293.66, 0.0],
         [110.00, 110.00, 123.47, 110.00, 98.00, 98.00, 110.00, 98.00,
          103.83, 103.83, 110.00, 103.83, 82.41, 82.41, 98.00, 82.41],
         108.0, 56.0, False, True),
        ("boss_caine.wav",
         [440.00, 523.25, 659.25, 587.33, 523.25, 659.25, 880.00, 783.99,
          698.46, 659.25, 587.33, 523.25, 493.88, 587.33, 659.25, 783.99],
         [110.00, 110.00, 164.81, 110.00, 130.81, 130.81, 196.00, 130.81,
          146.83, 146.83, 220.00, 146.83, 123.47, 123.47, 164.81, 196.00],
         168.0, 58.0, True, False),
        ("boss_kaufmo.wav",
         [466.16, 622.25, 554.37, 466.16, 698.46, 659.25, 554.37, 466.16,
          739.99, 698.46, 622.25, 554.37, 830.61, 739.99, 622.25, 466.16],
         [116.54, 116.54, 174.61, 110.00, 116.54, 116.54, 185.00, 116.54,
          138.59, 138.59, 207.65, 138.59, 110.00, 123.47, 138.59, 155.56],
         184.0, 58.0, False, True),
        ("candy_western.wav",
         [587.33, 739.99, 880.00, 739.99, 659.25, 783.99, 987.77, 783.99,
          587.33, 880.00, 987.77, 1174.66, 987.77, 880.00, 739.99, 659.25],
         [146.83, 220.00, 146.83, 220.00, 164.81, 246.94, 164.81, 246.94,
          146.83, 220.00, 196.00, 293.66, 146.83, 220.00, 146.83, 196.00],
         156.0, 56.0, True, False),
        ("manor_gothic.wav",
         [392.00, 466.16, 587.33, 554.37, 466.16, 587.33, 698.46, 622.25,
          587.33, 554.37, 466.16, 392.00, 369.99, 466.16, 587.33, 392.00],
         [98.00, 146.83, 98.00, 146.83, 116.54, 174.61, 116.54, 174.61,
          130.81, 196.00, 116.54, 174.61, 92.50, 138.59, 98.00, 146.83],
         148.0, 56.0, False, True),
        ("spudsys_rush.wav",
         [587.33, 659.25, 783.99, 880.00, 783.99, 659.25, 587.33, 523.25,
          659.25, 783.99, 987.77, 1046.50, 987.77, 880.00, 783.99, 659.25],
         [130.81, 164.81, 196.00, 164.81, 146.83, 174.61, 220.00, 174.61,
          164.81, 196.00, 246.94, 196.00, 130.81, 196.00, 164.81, 130.81],
         162.0, 54.0, True, False),
    ]
    for name, lead, bass, bpm, dur, bright, spooky in tracks:
        full_path = os.path.join(out_dir, name)
        synth_track(full_path, lead, bass, bpm, dur, bright, spooky)
        size_mb = os.path.getsize(full_path) / (1024 * 1024)
        print(f"Generated {name}: {size_mb:.1f} MB")


if __name__ == "__main__":
    main()
