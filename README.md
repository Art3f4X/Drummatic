

<p><img src="source/docs/img/boot.png" width="480" alt="Drummatic"></p>

**We present to you... A synth drum machine for the M-VAVE FM-1, in the spirit of the classic 80s rhythm computers.**
15 sounds + accent, 16-step XOX sequencer, 256 patterns (4 banks of 64), 4 synth kits + 4 user kits, performance FX.
No samples: every sound is synthesized.
It replaces the FM-1's firmware 
(built on [Hortator](https://github.com/deadactive/hortator) / Felucca, GPL-3.0).

> Free and open source, made by a fan, not by M-VAVE. Use it at your own risk.

---

## Install (2 minutes)

### **[▶ Install in your browser](https://art3f4x.github.io/Drummatic/)**

1. Open the link above in **Chrome, Edge or Brave** on a computer.
2. Plug the FM-1 into the computer with a USB data cable.
3. Click **Install**, allow MIDI when the browser asks, and wait for **Done**. The FM-1 restarts with DRUMMATIC.

Brave: if it says the browser can't install, allow **MIDI devices** in the site settings (icon left of the
address). Safari can't install firmware; use one of the browsers above.

No browser? **[Download the Windows installer](../../raw/builds/Drummatic-installer.exe)**, double-click it and
click **Install** (Windows warns about an unknown app? **More info → Run anyway**).

---

The same guide as a PDF to print: **[Drummatic-Tutorial.pdf](Drummatic-Tutorial.pdf)**.

**3D-printed skin** with all the Drummatic labels (steps 1–16, knobs, FX): **[Drummatic skin on Printables](https://www.printables.com/model/1971610-drummatic-skin-for-m-vave-fm-1)**.

<!-- tutorial:start (made from TUTORIAL.md by source/tools/sync_readme.py: edit TUTORIAL.md, not this) -->
## Contents

- [Install](#install-2-minutes)
1. [What is Drummatic?](#1-what-is-drummatic)
2. [Your first beat in 5 minutes](#2-your-first-beat-in-5-minutes)
3. [The panel: what every control does](#3-the-panel-what-every-control-does)
4. [The screen](#4-the-screen)
5. [Patterns and banks](#5-patterns-and-banks)
6. [Kits: choosing your sounds](#6-kits-choosing-your-sounds)
7. [Shaping a sound](#7-shaping-a-sound)
8. [ADSR and GATE: the variable-envelope sequencer](#8-adsr-and-gate-the-variable-envelope-sequencer)
9. [Mix and match, and your own kits](#9-mix-and-match-and-your-own-kits)
10. [Performance FX](#10-performance-fx)
11. [Saving](#11-saving)
12. [Recipes: things to try](#12-recipes-things-to-try)
13. [Troubleshooting and FAQ](#13-troubleshooting-and-faq)
14. [Quick reference card](#14-quick-reference-card)
- [Build it yourself](#build-it-yourself) · [Credits](#credits) · [The synth engine](#the-synth-engine)

---

## 1. What is Drummatic?

Drummatic turns the FM-1 into an 80s-style rhythm computer:

- **15 drum sounds + accent**, played by a **16-step XOX sequencer** (one white key = one step).
- **256 patterns**: 4 banks of 64, ready to play, from disco and house to samba, EBM and trap.
- **4 synth kits** (SDS, LATIN, DRUMS, FM) and **4 slots for your own kits**.
- **No samples**: every sound is synthesized live, so every sound can be bent: pitch, decay, filter, noise,
  FM, an ADSR envelope, and a gate per step.
- **Performance FX**: stutter, vinyl scratch, tape stop, bitcrusher, reverb, delay, solo.

---

## 2. Your first beat in 5 minutes

Switch the FM-1 on. After the start screen you see the **step grid**: 16 rows of sounds, 16 columns of steps.

**Play a ready-made pattern**

1. Press **PLAY**. Pattern **A1** plays.
2. Turn **PRESETS** to try other patterns. While playing, the new one starts at the next bar.
3. Turn **ALGORITHM** to change the tempo (40–240 BPM).
4. Press **PLAY** again to stop.

<p><img src="source/docs/img/main.png" width="320" alt="main"> <img src="source/docs/img/main-playing.png" width="320" alt="main-playing"></p>

*Left: the main screen. Right: playing (the step strip shows where it is).*

**Make your own**

1. Turn **PRESETS** to an empty pattern, or hold **REC** for 1 second to clear the selected sound's line.
2. Turn **SELECT** to choose a sound: the selected row is highlighted. Start with the kick (row 1).
3. Press white keys **1, 5, 9, 13**: four kicks, one on every beat. The keys light up where a step is on.
4. Turn **SELECT** to the snare and press keys **5** and **13**.
5. Turn **SELECT** to the closed hat and press every odd key: **1 3 5 7 9 11 13 15**.
6. Press **PLAY**. That's a beat.
7. Press **SAVE** to keep it.

**Make it groove**

- Hold **SEL** and turn **PRESETS**: **shuffle** 0–6 swings the off-beats.
- Turn **SELECT** to **ACCENT** (row 16) and set steps: accented steps hit harder.

---

## 3. The panel: what every control does

![Drummatic controls on the FM-1](source/docs/controls.svg)

### The knobs

| Control | Does |
|---|---|
| **MASTER** | total volume |
| **SELECT** | choose the sound (row) to edit |
| **ALGORITHM** | tempo |
| **PRESETS** | choose the pattern |
| **KNOB 1–4** | VOL / PIT / DEC / CUT of the whole mix (or of one voice: see EDIT) |

### The white keys

The 16 white keys are the 16 steps of the selected sound. Press one to switch that step on or off.

### The buttons

| Button | Does |
|---|---|
| **PLAY** | start / stop |
| **REC** (hold 1 s) | clear the selected sound's steps |
| **SAVE** | save everything |
| **EDIT** | on/off: white keys choose the voice to edit; KNOB 1–4 then edit only that voice |
| **SEL** (hold) | the kit menu: SELECT or white key 1–8 picks the kit; with OCT: the bank; with PRESETS: shuffle |
| **ENV** | the sound-shaping pages, then the ADSR page |
| **LFO** | the kit list |
| **FX** | the effect knobs |
| **OCT− / OCT+** | previous / next pattern (hold SEL: bank) |

### The black keys

| Key | Does |
|---|---|
| **OP1 / OP2 / OP3** (hold) | stutter 1/4, 1/8, 1/16 |
| **OP4** (hold) | vinyl backwards |
| **OP5** (hold) | vinyl forwards |
| **OP6** (hold) | tape stop |
| **PIT** | bitcrusher on/off |
| **GLO** | reverb on/off |
| **MONO** | solo the selected sound on/off |
| **POLY** | delay on/off |
| **top black key** (hold) | GATE recording (chapter 8) |

---

## 4. The screen

**The grid (top)**

- Each row is a sound. The coloured box on the left shows its name; the colour is the kit it comes from.
- ● = the first sound of a row, ○ = the second (some rows hold two sounds that share one voice, like closed and
  open hat: a new hit cuts the other).
- The playing step is marked; the STEP strip numbers the beats 1, 5, 9, 13.
- A row's name fades as its VOL goes down.

**The boxes (bottom)**

- **TEMPO**: the BPM.
- **TRACK**: the selected sound, its kit, and its VOL PIT DEC CUT.
- **MODE**: PLAY/STOP, shuffle, the pattern (e.g. **A12**) and its name, `USER` once you change it, `*` when
  not saved. The **ALL** line shows the whole mix's knobs (V P D C).

<p><img src="source/docs/img/main-drums.png" width="320" alt="main-drums"></p>

*The DRUMS kit: orange name boxes, the snare selected (TRACK box).*

**Pop-ups**

- Hold **SEL** or switch **EDIT** on: all 16 keys with their sounds, in their kit colours.
- Switch bank: a big box shows the bank's letter and kit.

<p><img src="source/docs/img/sel-kit.png" width="320" alt="sel-kit"> <img src="source/docs/img/bank.png" width="320" alt="bank"></p>

*Left: SEL held (the kit menu). Right: the bank box after SEL + OCT+.*

---

## 5. Patterns and banks

There are **4 banks of 64 patterns**: **A1–A64**, **B1–B64**, **C1–C64**, **D1–D64**.

| Bank | Written for kit | Styles |
|---|---|---|
| **A** | DRUMS | disco, house, electro, funk, hip hop, boom bap, new wave, synthpop, rock, Motown, one drop, breakbeat, techno, Italo, Miami bass, shuffle |
| **B** | LATIN | son, rumba, mambo, songo, merengue, samba, bossa, baião, dance, breaks and fills |
| **C** | SDS | 80s pop, ballad, synth rock, tom disco, EBM, electro funk, new beat, darkwave, hi-NRG, "pew pew", industrial, space |
| **D** | FM | FM pop, city pop, J-pop, new jack, garage, 2-step, glitch, bell house, synthwave, trap, deep/tech house, gamelan, dub |

- **PRESETS** or **OCT− / OCT+**: the next / previous pattern. While playing, the switch happens at the end of
  the bar, so you can chain patterns live.
- **SEL + OCT− / OCT+**: the next / previous bank.
- Banks A, C and D have 16 grooves in 4 versions: **1** (main), **2** (variation), **FILL** (a roll at the end),
  **BRK** (a break). Play 1 → 2 → 1 → FILL for an instant arrangement.
- Every bank plays with every kit: try the LATIN patterns on the FM kit.
- **SEL + SAVE** brings back the bank's factory patterns (press SAVE after to keep them).

---

## 6. Kits: choosing your sounds

| Key | Kit | Colour | Sound |
|---|---|---|---|
| 1 | **SDS** | baby blue | electronic hexagonal-pad drums: every voice built like an SDS-800 channel |
| 2 | **LATIN** | red | an 80s Latin percussion box: bongos, congas, timbales, agogo, whistles, chime |
| 3 | **DRUMS** | orange | a classic analog kit: deep swept kick, snappy snares, toms, metal hats and cymbals |
| 4 | **FM** | white | digital FM drums: punchy kicks, glassy bells, woodblock, gong |
| 5–8 | **USER 1–4** | — | your own kits |

**Quick:** hold **SEL** and turn **SELECT** (or press white key 1–8).
**Kit list:** press **LFO**, press key 1–8 or turn KNOB 1, press **LFO** again to close.

Picking a kit sets all 15 keys to that kit's sounds. The patterns don't change, so one pattern sounds very
different on each kit.

<p><img src="source/docs/img/kits.png" width="320" alt="kits"></p>

*The kit list (LFO): DRUMS picked; 5–8 are free for your own kits.*

### The 16 sounds per kit

| Key | SDS | LATIN | DRUMS | FM |
|---|---|---|---|---|
| 1 | kick 1 | hi bongo | bass drum 1 | FM kick 1 |
| 2 | kick 2 | low bongo | bass drum 2 | FM kick 2 |
| 3 | snare 1 | mute hi conga | snare 1 | FM snare 1 |
| 4 | snare 2 | open hi conga | snare 2 | FM snare 2 |
| 5 | snare 3 ("pew") | low conga | low tom | FM low tom |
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

---

## 7. Shaping a sound

### Level 1: the four sound knobs

KNOB 1–4 are **VOL, PIT, DEC, CUT**.

| Knob | Range | What it does |
|---|---|---|
| **VOL** | 1–100 | volume (60 = normal, higher = louder) |
| **PIT** | −50…+50 | pitch in semitones |
| **DEC** | 1–100 | length (60 = the kit's sound, higher = longer) |
| **CUT** | 1–100 | low-pass filter (100 = open, lower = darker) |

- **EDIT off:** the knobs change **the whole mix** at once. Great live: turn PIT down for a slow, heavy drop,
  DEC down to make everything tight, CUT down for a muffled breakdown.
- **EDIT on:** press a white key to choose a voice; the knobs change **only that voice**. Press EDIT again to
  go back to the steps.

Both add up: a voice plays with its own setting and the mix setting on top.

<p><img src="source/docs/img/edit.png" width="320" alt="edit"> <img src="source/docs/img/edit-snare.png" width="320" alt="edit-snare"></p>

*EDIT on: press a key to choose the voice; its own VOL PIT DEC CUT show on top.*

### Level 2: the SYNTH page (ENV)

Choose a sound with **SELECT**, then press **ENV**. Four more knobs, −15…+15 (0 = the kit's sound):

| Knob | Name | What it does |
|---|---|---|
| 1 | **SNAP** | noise amount: the crack of a snare, the click of a kick |
| 2 | **SWEEP** | how far the pitch drops: from a dull thud to a laser "pew" |
| 3 | **FM** | brightness (hats and cymbals: the metal level) |
| 4 | **COLOR** | the noise filter, darker ↔ brighter |

<p><img src="source/docs/img/env-synth.png" width="320" alt="env-synth"></p>

*The SYNTH page on the DRUMS snare.*

### The SDS kit's pages

SDS sounds work like a channel of the classic SDS-800: tone + noise → one sweeping filter → one decay, plus a
click. ENV has two pages for them:

| Page | KNOB 1 | KNOB 2 | KNOB 3 | KNOB 4 |
|---|---|---|---|---|
| **SDS 1/2** | FILTER: filter pitch | SWEEP: filter sweep | BEND: pitch bend up/down | BAL: noise ↔ tone |
| **SDS 2/2** | CLK P (kicks) / RESO (snares) / SKIN (toms) | CLICK: click level | SENS: softer hits sweep less | – |

<p><img src="source/docs/img/env-sds1.png" width="320" alt="env-sds1"> <img src="source/docs/img/env-sds2.png" width="320" alt="env-sds2"></p>

*The two SDS pages (here on SDS snare 1: its own control is RESO).*

Accented steps hit harder, so the filter sweeps further: put the ACCENT row to work on SDS toms.

Press **ENV** again to go to the next page; after the last page it closes.

---

## 8. ADSR and GATE: the variable-envelope sequencer

### The ADSR page

The last **ENV** page is an envelope over the selected sound (all kits):

| Knob | Name | Range | What it does |
|---|---|---|---|
| 1 | **ATTACK** | 0–30 | fade in (0 = instant, 30 ≈ 8 s) |
| 2 | **DECAY** | 0–30 | how fast it falls to SUSTAIN |
| 3 | **SUSTAIN** | 0–30 | the level held while the gate is open (30 = full) |
| 4 | **RELEASE** | 0–30 / OFF | the fade after the gate closes (OFF = no cut) |

<p><img src="source/docs/img/env-adsr.png" width="320" alt="env-adsr"></p>

![ADSR and the gate](source/docs/img/adsr-gate.svg)

**0 / 15 / 30 / OFF** is the sound unchanged. The envelope can shape and shorten a sound, not make it ring
longer than its own decay (use DEC for that).

### The gate

The **gate** is how long a hit is "held". By default it's one step (a 16th note). When it closes, RELEASE
fades the sound. So: **RELEASE must be below OFF** for the gate to do anything.

### GATE recording: a gate per step

![GATE recording](source/docs/img/gate-howto.svg)

1. Choose a sound with **SELECT** and set its ADSR: e.g. SUSTAIN 30, RELEASE 5.
2. **Hold the top black key** (far right, between keys 15 and 16). The sequencer stays on screen.
3. **Hold a white key** and let go. That step turns on, you hear the sound for as long as you hold, and the
   hold time becomes that step's gate (¼ to 3¾ steps, in quarter steps).
4. Do it for more steps: short taps for tight hits, long holds for long ones.
5. Let go of the black key and press **PLAY**: each step plays with its own length.

Ideas: an open hat that's short on the off-beats and long before the snare; a tom roll that gets longer; a
long FM bell drone on step 1 with short ones after.

Gates are saved with **SAVE**, per pattern.

---

## 9. Mix and match, and your own kits

### Any sound on any key

1. Press **EDIT** (on).
2. Press the white key you want to change.
3. Turn **ALGORITHM**: scroll through that kit's 15 sounds.
4. Turn **PRESETS**: take the sound from another kit.
5. Press **EDIT** again when done (ALGORITHM is the tempo again).

Now your kick can come from the SDS kit, your snare from DRUMS and your hats from FM.

### Save it as a user kit

1. Set everything up: the sounds, VOL/PIT/DEC/CUT, the ENV pages, ADSR.
2. Press **LFO** (the kit list), then **SAVE**: keys 5–8 light up.
3. Press **5, 6, 7 or 8**. Your kit is stored there (USER 1–4).

Load it any time with **SEL + key 5–8**, like any other kit.

---

## 10. Performance FX

**Hold** OP1–OP6 for momentary effects; **press** PIT, GLO, MONO, POLY to switch effects on/off.

| Key | Effect | Tip |
|---|---|---|
| OP1 / OP2 / OP3 | stutter 1/4, 1/8, 1/16 | hold through the last beat of a bar for a build-up |
| OP4 | vinyl back: tap = nudge, hold = slows, stops, reverses | the DJ rewind |
| OP5 | vinyl forward: tap = nudge, hold = fast forward | |
| OP6 | tape stop: the longer you hold, the slower | let go on the 1 |
| PIT | bitcrusher | |
| GLO | reverb | |
| MONO | solo the selected sound | |
| POLY | delay | |

**FX knobs:** press **FX**. The 4 knobs edit the last effect you touched (or turn **SELECT** to choose):

<p><img src="source/docs/img/fx.png" width="320" alt="fx"></p>

*FX: the stutter's knobs; the row underneath shows which effects are on.*

| Effect | KNOB 1 | KNOB 2 | KNOB 3 | KNOB 4 |
|---|---|---|---|---|
| STUT | mix | rates | filter (left LP, right HP) | quantize |
| VINYL | top speed | backward speed | push | return time |
| TAPE | stop time | spin-up time | depth | dark |
| CRSH | bits | sample rate | mix | drive |
| VERB | amount | size | damping | room / hall |
| SOLO | others' level | boost | others' low-pass | others into the delay |
| DLY | time | feedback | mix | colour |

Press **FX** again to go back. FX settings are not saved.

---

## 11. Saving

- **SAVE** stores everything: the bank's 64 patterns, gates, every sound setting, kits, ADSR and the mix knobs.
- While playing, SAVE waits until you stop (flash writes would interrupt the sound).
- A `*` after the pattern name means unsaved changes.
- Switching bank saves unsaved edits first.
- Everything loads again at power-on.

---

## 12. Recipes: things to try

- **Instant arrangement:** play pattern 1, then 2, then 1, then FILL (bank A: e.g. A1 → A2 → A1 → A3).
- **Breakdown:** EDIT off, turn CUT down to ~30 and VOL up a bit; bring CUT back up on the drop.
- **Half-time pitch drop:** EDIT off, PIT −12 for an octave down on everything.
- **Laser snare:** SDS kit, snare 3, ENV: SWEEP up. Or any snare: SWEEP up on the SYNTH page.
- **Tuned toms:** EDIT on, choose each tom, set PIT so they form a chord (0, 3, 7, 12).
- **808-style long kick:** DRUMS kit, kick, EDIT on: DEC 90, PIT −5, ENV SNAP −5.
- **Gated hats:** ADSR on the open hat: SUSTAIN 30, RELEASE 3; then GATE-record short and long steps.
- **Trance gate pads:** FM bell, ATTACK 8, SUSTAIN 25, RELEASE 10; GATE-record every step long.
- **Live scratch:** tap OP4 / OP5 on the off-beats.
- **Ending:** hold OP6 (tape stop) and let go of PLAY at the end.

---

## 13. Troubleshooting and FAQ

**No sound.** Turn MASTER up. Check the mix VOL (EDIT off, KNOB 1) and the voice's VOL (EDIT on). MONO may be
soloing a quiet sound: press MONO.

**A sound is too short / silent after I played with ADSR.** Set the ADSR page back to 0 / 15 / 30 / OFF.

**The gate does nothing.** RELEASE on the ADSR page must be below OFF.

**The knobs change everything instead of one sound.** EDIT is off: press EDIT and choose the voice.

**My patterns are gone after switching bank.** Each bank has its own 64 patterns; switch back.

**I want the factory patterns back.** SEL + SAVE, then SAVE.

**The panel buttons react wrongly.** Hold OCT− + OCT+ while switching on: the panel setup.

**Does it use samples?** No. Every sound is synthesized.

**Is it free?** Yes, GPL-3.0. The source is on GitHub; change a number in `drummatic_synth.h` and the next
build has your sound.

---

## 14. Quick reference card

| Do this | Result |
|---|---|
| PLAY | start / stop |
| white key | step on/off |
| SELECT | choose the sound |
| ALGORITHM | tempo |
| PRESETS | pattern |
| OCT− / OCT+ | pattern −1 / +1 |
| SEL + OCT | bank |
| SEL + PRESETS | shuffle |
| SEL + SELECT / key 1–8 | kit |
| SEL + SAVE | factory patterns back |
| REC (hold 1 s) | clear the selected line |
| KNOB 1–4 | VOL PIT DEC CUT (mix; EDIT on: voice) |
| EDIT + white key | choose the voice to edit |
| EDIT + ALGORITHM / PRESETS | that key's sound / its kit |
| ENV | SYNTH page → (SDS page 2) → ADSR → off |
| top black key + hold white key | GATE: step on, gate = hold time |
| LFO | kit list (SAVE + 5–8: save a user kit) |
| FX | effect knobs |
| OP1–OP6 (hold) | stutter, vinyl, tape stop |
| PIT / GLO / MONO / POLY | crush / reverb / solo / delay |
| SAVE | save everything |
| OCT− + OCT+ at power-on | panel setup |

---

*Drummatic is built on Hortator (DEADACTIVE) / Felucca (Leo Kuroshita, Hügelton Instruments), GPL-3.0. Not
affiliated with M-VAVE, Roland, Linn or Simmons.*
<!-- tutorial:end -->

---

## Build it yourself

Every push to this repo builds automatically on GitHub Actions (`.github/workflows/build.yml`) and puts the
result on the `builds` branch. No local toolchain needed.

All the code is in `source/`. Locally (Linux / WSL), in `source/`: `tools/get_toolchain.sh`, then `DRUM_PACKAGE=1 DRUM_SITE=0 ./build.sh`.

Where things live:

| File | What |
|---|---|
| `source/firmware/src/drummatic.c` | the whole drum machine: sequencer, voices, screen, controls, saving |
| `source/tools/gen_patterns.py` | the 64 factory patterns (`x...x...` strings) → `drummatic_patterns.h` |
| `source/firmware/src/drummatic_synth.h` | the synth engine's tables and the 4 kits (60 sounds, one line each; the SDS voices in `T7_SDSV`) |
| `TUTORIAL.md` | the manual above: edit it, then `python source/tools/sync_readme.py` copies it in here and remakes the PDF |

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
