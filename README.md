# Drummatic

**A TR-727 / TR-707 style drum machine for the M-VAVE FM-1.**
15 sounds + accent, 16-step XOX sequencer, 64 patterns, 4 synth kits + 4 user kits, performance FX.
No samples: every sound is synthesized.
It replaces the FM-1's firmware (built on [Hortator](https://github.com/deadactive/hortator) / Felucca, GPL-3.0).

---

## 1. Install (2 minutes)

### **[▶ Install in your browser](https://koelcell.github.io/Drummatic/)**

1. Open the link above in **Chrome, Edge or Brave** on a computer.
2. Plug the FM-1 into the computer with a USB data cable.
3. Click **Install**, allow MIDI when the browser asks, and wait for **Done**. The FM-1 restarts with DRUMMATIC.

Brave: if it says the browser can't install, allow **MIDI devices** in the site settings (icon left of the
address). Safari can't install firmware; use one of the browsers above.

No browser? **[Download the Windows installer](../../raw/builds/Drummatic-installer.exe)**, double-click it and
click **Install** (Windows warns about an unknown app? **More info → Run anyway**).

---

## 2. The basics

| Do this | Result |
|---|---|
| **PLAY** | start / stop |
| **white key 1–16** | step on / off for the selected sound |
| **hold SEL + white key** | pick the sound to edit (key 16 = ACCENT) |
| **SELECT** knob | pick the sound to edit |
| **ALGORITHM** knob | tempo 40–240 BPM |
| **PRESETS** knob | pattern (while playing: switches on the next bar) |
| **hold SEL + PRESETS** | shuffle 0–6 |
| **OCT− / OCT+** | pattern −1 / +1 (hold SEL: jump a bank of 16) |
| **hold REC 1 s** | clear the selected sound's line |
| **MASTER** knob | total volume |

The white-key lights show the selected sound's line, with the playing step running over it.

### Sound knobs (KNOB 1–4)

| 1 | 2 | 3 | 4 |
|---|---|---|---|
| volume 0–30 | pitch ±24 semitones | decay 0–30 | filter cut-off 0–30 |

---

## 3. Saving

| Do this | Result |
|---|---|
| **SAVE** | saves all 64 patterns, sound settings and kit (while playing: saves at the next stop) |
| **hold SEL + SAVE** | reload the 64 factory patterns (press SAVE after to keep them) |

A `*` after the pattern name = unsaved changes. Saved stuff loads at power-on.

---

## 4. Patterns (64)

PRESETS / OCT pick them: **A1–D16**.

- **A** Afro-Cuban / Caribbean: son, rumba, mambo, cha cha, songo, merengue, cumbia, calypso, reggae, dembow…
- **B** Brazil / Latin: samba, bossa, baião, maracatu, frevo, tango, bomba…
- **C** dance / 80s: disco, house, electro, freestyle, Miami bass, new jack, Italo, hi-NRG, breakbeat…
- **D** solos, breaks and fills

The screen shows the pattern's name, or `USER` once you change it.

---

## 5. Kits — press **LFO**

| Key | Kit | Colour | Sounds |
|---|---|---|---|
| 1 | LATIN | blue | bongos, congas, timbales, agogo, cabasa, maracas, whistles, quijada, chime |
| 2 | DRUMS | orange | kicks, snares, toms, rim, cowbell, clap, tambourine, hats, crash, ride |
| 3 | ANALOG | yellow | big swept kicks, noisy snares, 5 "pew" toms, boom, hats, click, rim |
| 4 | FM | violet | FM kicks, snares, toms, woodblock, bell, clap, glass, hats, gong, ride |
| 5–8 | USER 1–4 | the kit it came from | your own kits (empty until you save one) |

Press white key 1–8 (or turn KNOB 1 or ALGORITHM), then **LFO** again to close.

**Save your own kit:** set up the sounds (any kit, mix and match, VOL / PIT / DEC / CUT, the SYNTH page), open
the kit screen (**LFO**), press **SAVE**, then white key **5–8**. Every key's sound and all its knobs go into that
user kit (and the whole bank is saved). Press another key to cancel.

### Mix and match (any key, any machine)

Hold the **top black key** (far right). While it is held only these work (everything else is ignored):

| Do this | Result |
|---|---|
| press a white key | pick that key |
| **ALGORITHM** | change its sound (scrolls through that machine's 15 sounds) |
| **PRESETS** | change which machine the sound comes from |

The screen shows all 16 keys, each in its machine's colour. **SAVE** keeps your mix. Picking a kit on the LFO
screen resets every key to that kit.

### The 16 keys

| Key | LATIN | DRUMS |
|---|---|---|
| 1 / 2 | hi / low bongo | bass drum 1 / 2 |
| 3 / 4 / 5 | mute hi / open hi / low conga | snare 1 / 2, low tom |
| 6 / 7 | hi / low timbale | mid / hi tom |
| 8 / 9 | hi / low agogo | rimshot / cowbell |
| 10 / 11 | cabasa / maracas | clap / tambourine |
| 12 / 13 | short / long whistle | closed / open hat |
| 14 / 15 | quijada / star chime | crash / ride |
| 16 | ACCENT | ACCENT |

Paired sounds share one voice, like the real machines (open hat cuts closed hat, etc.).

---

## 6. FX

### Black keys

| Key | Effect |
|---|---|
| **OP1 / OP2 / OP3** (hold) | stutter 1/4 · 1/8 · 1/16 (1/4 needs ≥ 81 BPM) |
| **OP4** (hold) | **vinyl back**: tap = nudge back, hold = slows, stops, then fast reverse (up to 3×) |
| **OP5** (hold) | **vinyl forward**: tap = nudge on, hold = fast forward (up to 3×) |
| **OP6** (hold) | **tape stop** — the longer you hold, the slower |
| **PIT** | bitcrusher on/off |
| **GLO** | reverb on/off |
| **MONO** | solo the selected sound on/off |
| **POLY** | delay on/off |
| **top black key** (hold) + white key | sound picker for that key (see below) |

Key lights show what's on.

### FX knobs — press **FX**

The lower screen turns into 4 knobs for **one effect**: the effect whose key you touched last (or turn
**SELECT** to step through them). The row of names under the knobs shows which effects are on (filled) and
which one the knobs edit (underlined).

| Effect | KNOB 1 | KNOB 2 | KNOB 3 | KNOB 4 |
|---|---|---|---|---|
| STUT (OP1–3) | mix | rates (4 8 16 / 8 16 32 / triplet) | filter (left low-pass, right high-pass) | quantize to the step |
| VINYL (OP4/5) | top speed | backward speed | push (how fast it gets there) | return time |
| TAPE (OP6) | stop time (0.1–3 s) | spin-up time | depth (15 = full stop) | dark (duller as it slows) |
| CRSH (PIT) | bits | sample rate | mix | drive |
| VERB (GLO) | amount | size | damping | room / hall |
| SOLO (MONO) | others' level | boost | others' low-pass | others into the delay |
| DLY (POLY) | time (1/16 – 1/2) | feedback | mix | colour |

Press **FX** again to go back to the sound knobs. FX settings are not saved.

---|---|---|---|
| crush amount | delay time (1/16 – 1/2) | delay feedback | reverb amount |

Press **FX** again to go back to the sound knobs. FX settings are not saved.

---

## 7. The screen

- Top: the 727-style step grid. ● = first sound of the row, ○ = second, the playing step is marked.
- Each row's name box has the colour of the kit its sound comes from (a row with two sounds: the first one's, or the second's while you edit it).
- A row's name gets fainter as its VOL goes down: grey-black at 30, gone at 0.
- Bottom: tempo, selected sound + its 4 knob values, pattern, play state.
- While SEL is held: a picker with all 16 sounds.

---

## 8. Build it yourself

Every push to this repo builds automatically on GitHub Actions (`.github/workflows/build.yml`) and puts the
result on the `builds` branch. No local toolchain needed.

Locally (Linux / WSL): `tools/get_toolchain.sh`, then `DRUM_PACKAGE=1 DRUM_SITE=0 ./build.sh`.

Where things live:

| File | What |
|---|---|
| `firmware/src/tr727.c` | the whole drum machine: sequencer, voices, screen, controls, saving |
| `tools/gen_727_patterns.py` | the 64 factory patterns (`x...x...` strings) → `tr727_patterns.h` |
| `firmware/src/tr727_synth.h` | the synth engine's tables and the 4 kits (60 sounds, one line each) |

---

## Credits

- Firmware base: Hortator (DEADACTIVE) on Felucca (Leo Kuroshita, Hügelton Instruments), GPL-3.0 — see
  [README-HORTATOR.md](README-HORTATOR.md) and [LICENSE](LICENSE).
- All sounds are synthesized by this firmware: no samples are included.
- Inspired by classic drum machines; not affiliated with Roland, Linn or Simmons.

---

## The synth engine

The four kits **LATIN, DRUMS, ANALOG, FM** come from one synth engine. Each
sound is built like an analog modular patch: a tone oscillator (sine / triangle / square, or six squares for
metal hats and cymbals) with a pitch sweep and 2-operator FM, plus a noise source through a resonant filter, each
with its own decay. Pick them on the kit screen (**LFO**) or per key (hold the top black key).

**ENV** opens the SYNTH page for the selected sound (−15…+15, 0 = the kit's sound):

| KNOB 1 | KNOB 2 | KNOB 3 | KNOB 4 |
|---|---|---|---|
| SNAP: noise amount | SWEEP: pitch drop | FM: brightness / metal level | COLOR: noise filter |

VOL / PIT / DEC / CUT work as always. The synth knobs are saved with SAVE and in user kits.
