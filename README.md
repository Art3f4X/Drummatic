# Drummatic

**We present to you... A synth drum machine for the M-VAVE FM-1, in the spirit of the classic 80s rhythm computers.**
15 sounds + accent, 16-step XOX sequencer, 256 patterns (4 banks of 64), 4 synth kits + 4 user kits, performance FX.
No samples: every sound is synthesized.
It replaces the FM-1's firmware 
(built on [Hortator](https://github.com/deadactive/hortator) / Felucca, GPL-3.0).

---

## 1. Install (2 minutes)

### **[▶ Install in your browser](https://art3f4x.github.io/Drummatic/)**

1. Open the link above in **Chrome, Edge or Brave** on a computer.
2. Plug the FM-1 into the computer with a USB data cable.
3. Click **Install**, allow MIDI when the browser asks, and wait for **Done**. The FM-1 restarts with DRUMMATIC.

Brave: if it says the browser can't install, allow **MIDI devices** in the site settings (icon left of the
address). Safari can't install firmware; use one of the browsers above.

No browser? **[Download the Windows installer](../../raw/builds/Drummatic-installer.exe)**, double-click it and
click **Install** (Windows warns about an unknown app? **More info → Run anyway**).

---

**New here? Read the [step-by-step tutorial](TUTORIAL.md) ([PDF](Drummatic-Tutorial.pdf)).**

## How to play: every control at a glance

![Drummatic controls on the FM-1](source/docs/controls.svg?v=12)

**Key combos**

- **EDIT** (on / off): while on, a white key picks the voice to edit (key 16 = ACCENT) and KNOB 1–4 set that voice's VOL / PIT / DEC / CUT; off, KNOB 1–4 set them for the whole mix
- **SEL + SELECT knob** or **SEL + white key 1–8**: pick the kit (sound pack; 5–8 your own)
- **SEL + PRESETS**: shuffle 0–6
- **SEL + OCT− / OCT+**: switch bank (A DRUMS, B LATIN, C SDS, D FM)
- **SEL + SAVE**: reload the 64 factory patterns
- **LFO, then SAVE, then key 5–8**: save your own kit
- **top black key (hold) + hold a white key**: GATE, that step on and its gate as long as you held the key
- **EDIT on + white key**, then **ALGORITHM** / **PRESETS**: give that key any sound from any kit
- **REC (hold 1 s)**: clear the selected sound's line
- **OCT− + OCT+ held at power-on**: panel setup

---

## 2. The basics

| Do this | Result |
|---|---|
| **PLAY** | start / stop |
| **white key 1–16** | step on / off for the selected sound |
| **EDIT on + white key** | pick the voice to edit (key 16 = ACCENT); press EDIT again to go back to the steps |
| **hold SEL + turn SELECT** or **+ white key 1–8** | pick the kit (the screen shows the 16 sounds in their kit colours while SEL is held) |
| **SELECT** knob | pick the sound to edit |
| **ALGORITHM** knob | tempo 40–240 BPM |
| **PRESETS** knob | pattern (while playing: switches on the next bar) |
| **hold SEL + PRESETS** | shuffle 0–6 |
| **OCT− / OCT+** | pattern −1 / +1 (hold SEL: the next / previous bank) |
| **hold REC 1 s** | clear the selected sound's line |
| **MASTER** knob | total volume |

The white-key lights show the selected sound's line, with the playing step running over it.

### Sound knobs (KNOB 1–4)

EDIT off: the whole mix (every voice at once; the screen's **ALL** line). EDIT on: only the voice being edited
(shown at the top of the EDIT screen). A voice plays with both: its own setting and the mix's on top.

| 1 | 2 | 3 | 4 |
|---|---|---|---|
| **VOL** 1–100 (60 = normal, above: louder) | **PIT** −50…+50 semitones | **DEC** 1–100 (60 = the kit's sound, above: longer) | **CUT** low-pass 1–100 (100 = open) |

---

## 3. Saving

| Do this | Result |
|---|---|
| **SAVE** | saves the bank's 64 patterns, sound settings and kits (while playing: saves at the next stop) |
| **hold SEL + SAVE** | reload the 64 factory patterns (press SAVE after to keep them) |

A `*` after the pattern name = unsaved changes. Saved stuff loads at power-on.

---

## 4. Patterns (256)

4 banks of 64, one per kit. **PRESETS** / **OCT− OCT+** pick the pattern (**A1–A64**), **SEL + OCT− / OCT+** the
bank. Every bank works with every kit, but each one is written for its own kit's sounds.

| Bank | For kit | What's in it |
|---|---|---|
| **A** | DRUMS | disco, house, electro, funk, hip hop, boom bap, new wave, synthpop, rock, Motown, one drop, breakbeat, techno, Italo, Miami bass, shuffle |
| **B** | LATIN | Afro-Cuban / Caribbean (son, rumba, mambo, songo, merengue…), Brazil / Latin (samba, bossa, baião…), dance, breaks and fills |
| **C** | SDS | 80s pop, ballad, synth rock, tom disco, EBM, electro funk, new beat, darkwave, hi-NRG, "pew pew", tom groove, big beat, goth, industrial, space, boom |
| **D** | FM | FM pop, city pop, J-pop, new jack, garage, 2-step, glitch, bell house, minimal, future funk, synthwave, trap, deep house, tech house, gamelan, dub |

Banks A, C and D have 16 grooves in 4 versions each: **1** (main), **2** (variation), **FILL** (a roll in the last beat),
**BRK** (a break). Switching bank with unsaved edits saves them first (stopped; while playing: stop and save first).

The screen shows the pattern's name, or `USER` once you change it.

---

## 5. Kits — press **LFO**

Four synth kits and four slots for your own. Every sound is made by the built-in synth engine (see
[The synth engine](#the-synth-engine)): no samples.

| Key | Kit | Colour | Character |
|---|---|---|---|
| 1 | **SDS** | baby blue | the hexagonal-pad sound: every voice built like an SDS-800 channel (see [below](#the-sds-kit)); the kit it starts with |
| 2 | **LATIN** | red | an 80s Latin percussion box: tuned skins, metal agogo, shakers, whistles, a chime |
| 3 | **DRUMS** | orange | a classic analog kit: deep swept kick, snappy snares, toms, metal hats and cymbals |
| 4 | **FM** | white | digital FM drums: punchy FM kick and toms, glassy bells, woodblock, gong, bright hats |
| 5–8 | **USER 1–4** | the kit it came from | your own kits (EMPTY until you save one) |

Press white key 1–8 (or turn KNOB 1 or ALGORITHM), then **LFO** again to close. Quicker: hold **SEL** and turn **SELECT** (or press white key 1–8). The kit's colour marks the STEP
strip on top and the row names.

### The 16 keys

| Key | SDS | LATIN | DRUMS | FM |
|---|---|---|---|---|
| 1 | kick 1 | hi bongo | bass drum 1 | FM kick 1 |
| 2 | kick 2 | low bongo | bass drum 2 | FM kick 2 |
| 3 | snare 1 | mute hi conga | snare 1 | FM snare 1 |
| 4 | snare 2 | open hi conga | snare 2 | FM snare 2 |
| 5 | snare 3 ("pew" snare) | low conga | low tom | FM low tom |
| 6 | tom 1 | hi timbale | mid tom | FM mid tom |
| 7 | tom 2 | low timbale | hi tom | FM hi tom |
| 8 | tom 3 | hi agogo | rimshot | woodblock |
| 9 | tom 4 | low agogo | cowbell | bell |
| 10 | tom 5 | cabasa | hand clap | FM clap |
| 11 | boom | maracas | tambourine | glass |
| 12 | hat | short whistle | closed hat | FM hat |
| 13 | open hat | long whistle | open hat | FM open hat |
| 14 | click | quijada | crash | gong |
| 15 | rim | star chime | ride | FM ride |
| 16 | ACCENT | ACCENT | ACCENT | ACCENT |

Sounds that share a row on the screen share one voice (a new hit cuts the other: open hat cuts closed hat, the
two bongos, and so on).

### Mix and match (any key, any kit)

Press **EDIT** (on). Then:

| Do this | Result |
|---|---|
| press a white key | pick that key |
| **ALGORITHM** | change its sound (scrolls through that kit's 15 sounds) |
| **PRESETS** | change which kit the sound comes from |

The screen shows all 16 keys, each in its kit's colour. Press **EDIT** again to go back (ALGORITHM is the tempo
again). **SAVE** keeps your mix. Picking a kit on the LFO
screen resets every key to that kit.

### Save your own kit (USER 1–4)

1. Set up the sounds: any kit, mix and match, VOL / PIT / DEC / CUT, the SYNTH page (**ENV**).
2. Open the kit screen (**LFO**) and press **SAVE**: keys 5–8 light up.
3. Press white key **5–8**. Every key's sound and all its knobs go into that user kit, and the bank is saved.

Press any other key to cancel. Pick the user kit later with key 5–8 like any other kit.

### Shape a sound — press **ENV** (the SYNTH page)

Four extra knobs for the selected sound, on top of VOL / PIT / DEC / CUT. They go −15…+15; 0 is the kit's sound.

| KNOB 1 | KNOB 2 | KNOB 3 | KNOB 4 |
|---|---|---|---|
| **SNAP**: noise amount (the crack of a snare, the click of a kick) | **SWEEP**: how far the pitch drops (the "pew") | **FM**: brightness; on hats and cymbals the metal level | **COLOR**: the noise filter, darker ↔ brighter |

Press **ENV** again for the **ADSR** page (below), once more to go back. The synth knobs are saved with SAVE and
in user kits.

### ADSR — the last **ENV** page

An envelope over the selected sound (every kit, the SDS one too), 0–30 each. **0 / 15 / 30 / OFF** is the
sound as it is.

| KNOB 1 | KNOB 2 | KNOB 3 | KNOB 4 |
|---|---|---|---|
| **ATTACK**: fade in (0 = instant … 30 ≈ 8 s) | **DECAY**: how fast it falls to SUSTAIN | **SUSTAIN**: the level held (30 = full) | **RELEASE**: the fade after one step (OFF = no cut) |

The gate is one step (a 16th at the tempo) unless you record one (**GATE**, below): the sound holds at SUSTAIN
for the gate, then RELEASE fades it. The envelope shapes the sound's own decay; it can shorten a sound but not
make it ring longer (use DEC for that).

### GATE — the top black key

Hold the **top black key** (far right, between keys 15 and 16). The sequencer stays on screen. Now **hold a
white key**: that step of the selected sound turns on, the sound plays while you hold, and the time you held it
becomes that step's **gate** (in quarter steps, ¼ to 3¾ steps). Each step can have its own gate: a variable
envelope XOX. The gate only cuts a sound when its ADSR **RELEASE** is set below OFF. Gates are saved with SAVE.

### The SDS kit

Every SDS sound is built like a channel of the SDS-800: a **tone** oscillator that **bends** up or down as it
dies, a **noise** source, the two mixed and sent through one **low-pass filter** that opens on the hit and closes
again (**filter sweep**: the harder the hit, the more it sweeps; accented steps hit hard), one **decay** for all of
it and a **click** on top. Each drum has one control of its own: the bass drums the click's pitch, the snares the
filter's **resonance** (a pitched whistle), the toms a **second skin** (odd harmonics: bell-like).

On an SDS sound, VOL / PIT / DEC / CUT are level, tone pitch, decay and an extra low-pass, and **ENV** has two
pages, then the ADSR page (press ENV again for the next, after ADSR it closes):

| Page | KNOB 1 | KNOB 2 | KNOB 3 | KNOB 4 |
|---|---|---|---|---|
| **SDS 1/2** | **FILTER**: filter pitch | **SWEEP**: filter sweep | **BEND**: pitch bend, up ↔ down | **BAL**: noise ↔ tone |
| **SDS 2/2** | **CLK P** / **RESO** / **SKIN**: the drum's own | **CLICK**: click level | **SENS**: how much softer hits sweep less | – |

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
| **top black key** (hold) + white key (hold) | GATE: the step on, its gate = how long you held it ([GATE](#gate--the-top-black-key)) |

Key lights show what's on.

### FX knobs — press **FX**

The lower screen turns into 4 knobs for **one effect**: the effect whose key you touched last (or turn
**SELECT** to step through them). The row of names under the knobs shows which effects are on (filled) and
which one the knobs edit (underlined).

| Effect | KNOB 1 | KNOB 2 | KNOB 3 | KNOB 4 |
|---|---|---|---|---|
| STUT (OP1–3) | mix | rates (4 8 16 / 8 16 32 / triplet) | filter (left low-pass, right high-pass) | quantize to the step |
| VINYL (OP4/5) | top speed | backward speed | push (how fast it gets there) | return time |
| TAPE (OP6) | stop time (0.1–3 s) | spin-up time | depth (30 = full stop) | dark (duller as it slows) |
| CRSH (PIT) | bits | sample rate | mix | drive |
| VERB (GLO) | amount | size | damping | room / hall |
| SOLO (MONO) | others' level | boost | others' low-pass | others into the delay |
| DLY (POLY) | time (1/16 – 1/2) | feedback | mix | colour |

Press **FX** again to go back to the sound knobs. FX settings are not saved.

---

## 7. The screen

- Top: the step grid. ● = first sound of the row, ○ = second, the playing step is marked. The STEP strip numbers the beats (1 5 9 13).
- Each row's name box has the colour of the kit its sound comes from (a row with two sounds: the first one's, or the second's while you edit it).
- Row names are short (9 letters, e.g. QUI/CHIME, CAB/MARAC, CRSH/RIDE, TOM5/BOOM) so they fit at the bigger text size.
- A row's name gets fainter as its VOL goes down: grey-black at 60 and up, gone near 1.
- Bottom: tempo, selected sound + its 4 knob values, pattern, play state.
- While EDIT is on or SEL is held: all 16 sounds in their kit colours (EDIT: the voice's VOL PIT DEC CUT on top; SEL: the kit's name).
- **ALL V60 P0 D60 C100** in the MODE box: the whole mix's knobs.

---

## 8. Build it yourself

Every push to this repo builds automatically on GitHub Actions (`.github/workflows/build.yml`) and puts the
result on the `builds` branch. No local toolchain needed.

All the code is in `source/`. Locally (Linux / WSL), in `source/`: `tools/get_toolchain.sh`, then `DRUM_PACKAGE=1 DRUM_SITE=0 ./build.sh`.

Where things live:

| File | What |
|---|---|
| `source/firmware/src/drummatic.c` | the whole drum machine: sequencer, voices, screen, controls, saving |
| `source/tools/gen_patterns.py` | the 64 factory patterns (`x...x...` strings) → `drummatic_patterns.h` |
| `source/firmware/src/drummatic_synth.h` | the synth engine's tables and the 4 kits (60 sounds, one line each; the SDS voices in `T7_SDSV`) |

---

## Credits

- Firmware base: Hortator (DEADACTIVE) on Felucca (Leo Kuroshita, Hügelton Instruments), GPL-3.0 — see
  [README-HORTATOR.md](source/README-HORTATOR.md) and [LICENSE](LICENSE).
- All sounds are synthesized by this firmware: no samples are included.
- Inspired by classic drum machines; not affiliated with Roland, Linn or Simmons.

---

## The synth engine

Each sound is built like an analog modular patch, or a DX-style FM drum:

- **Tone**: one oscillator (sine, triangle or square), or six detuned squares for metal (hats, cymbals, cowbell),
  with a **pitch sweep** (fast drop at the hit) and **2-operator FM** (its index decays for the bright attack).
- **Noise**: white noise through a resonant **state-variable filter** (low-, band- or high-pass); clap and quijada
  re-trigger it in bursts.
- **Envelopes**: tone and noise each have their own exponential decay; DEC shortens both.
- **SDS kit**: its own voice, an SDS-800 channel: tone (with bend) and noise mixed before one swept low-pass,
  one decay, a click, a second skin oscillator ([the SDS kit](#the-sds-kit)).

All 60 sounds are one line each in `source/firmware/src/drummatic_synth.h`: change a number, push, and the next build has
your sound.
