/* SPDX-License-Identifier: GPL-3.0-only */
/* Drummatic: a Roland TR-727 style rhythm composer on the FM-1.
 *
 * 15 Latin percussion voices (the TR-727 "Orig" samples, IMA ADPCM in SMP_DATA, zones TR7_Z0..) + an ACCENT track,
 * 16 steps x 16 patterns, XOX entry on the 16 white keys, the 727's LCD step grid on the screen.
 *
 *   (the firmware's only mode: Hortator's pages are not reachable)
 *   white key ............... step on / off for the selected instrument
 *   EDIT (or SCL) held + key  select the instrument (727 key order: HI/LOW BONGO .. STAR CHIME, key 16 = ACCENT)
 *   PLAY .................... start / stop
 *   OCT- / OCT+ ............. pattern - / + (64: A1..D16; with SEL held: a bank of 16 down / up)
 *   SAVE .................... all 64 patterns and the sound settings to flash (while playing: at the next stop);
 *                             they load at power-on
 *   REC held 1 s ............ clear the selected instrument's line
 *   SELECT .................. instrument ALGORITHM ... tempo       PRESETS ... pattern (SEL held: shuffle)
 *   SEL + SAVE .............. the 64 factory patterns back into the bank (SAVE keeps them)
 *   MASTER .................. the total volume
 *   KNOB 1..4 ............... the selected instrument's VOLUME, PITCH, DECAY, FILTER cut-off
 *   FX (toggle) ............. KNOB 1..4 = CRUSH, DELAY TIME, DELAY FEEDBACK, REVERB amount (the lower screen: 4 knobs)
 *   black keys: OP1 OP2 OP3 (held) stutter 1/4 1/8 1/16, OP4 / OP5 (held) the record pulled back / pushed on
 *               (a nudge .. 3x backwards / forwards), OP6 (held) tape stop,
 *               PIT bitcrusher, GLO reverb, MONO solo the selected voice, POLY delay (these four: tap on / off),
 *               the top black key held + a white key: that key's sound, ALGORITHM the sound, PRESETS its kit
 * The 727 goes into Hortator's master (fx.c mix_block): its delay and reverb buses, its PERFORM layer (perform.c:
 * stutter, tape stop, crush), the MASTER level and the limiter.
 *
 * Key LEDs: idle, the 16 white keys show the selected instrument's line with the playing step running over it;
 * SCL held, they show which instrument is selected.
 * Voices share circuits as on the 727 (one sound per pair: a hit cuts its partner). */

#define T7_INST 15u
#define T7_ACC 15u                  /* track 16: ACCENT */
#define T7_NTRK 16u
#define T7_NPAT 64u                 /* the patterns of a bank (4 banks: A DRUMS, B LATIN, C ANALOG, D FM) */
#define T7_NBANK 4u
#define T7_NGRP 9u
enum { FX_STUT, FX_VINYL, FX_TAPE, FX_CRUSH, FX_VERB, FX_SOLO, FX_DLY, FX_N };   /* the effects (FX page) */
#define T7_INK 0x2104u              /* .. dark grey ink (#202020) */
#define T7_BLUE RGB(0xE8, 0x33, 0x2A) /* LATIN: red */

/* two layouts (gen_samples.py TR7_KIT_LAYOUT): 0 the 727's Latin set, 1 the 707's drums. Voice groups: a new hit
 * cuts its group's sound (the 727's pairs; the 707's shared buttons and its hats) */
#define T7_NLAY 5u                  /* 0 the 727, 1 the 707, 2 the LinnDrum, 3 the Simmons SDS7, 4 FM DRUMS */
static const uint8_t T7_GROUP_L[T7_NLAY][T7_INST] = {{0, 0, 1, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7},
                                                     {0, 0, 1, 1, 2, 3, 4, 5, 5, 6, 6, 7, 7, 8, 8},
                                                     {0, 0, 1, 1, 2, 3, 4, 5, 5, 6, 6, 7, 7, 8, 8},
                                                     {0, 0, 1, 1, 1, 2, 3, 4, 4, 5, 5, 6, 6, 7, 7},
                                                     {0, 0, 1, 1, 2, 3, 4, 5, 5, 6, 6, 7, 7, 8, 8}};
static const char *const T7_NAME_L[T7_NLAY][T7_NTRK] = {
    {"HI BONGO", "LOW BONGO", "MUTE HI CONGA", "OPEN HI CONGA", "LOW CONGA", "HI TIMBALE", "LOW TIMBALE",
     "HI AGOGO", "LOW AGOGO", "CABASA", "MARACAS", "SHORT WHISTLE", "LONG WHISTLE", "QUIJADA", "STAR CHIME", "ACCENT"},
    {"BASS DRUM 1", "BASS DRUM 2", "SNARE DRUM 1", "SNARE DRUM 2", "LOW TOM", "MID TOM", "HI TOM", "RIMSHOT",
     "COWBELL", "HAND CLAP", "TAMBOURINE", "CLOSED HAT", "OPEN HAT", "CRASH", "RIDE", "ACCENT"},
    {"KICK", "KICK ME", "SNARE", "LOW SNARE", "LOW TOM", "MID TOM", "HI TOM", "SIDESTICK", "COWBELL", "CLAP",
     "TAMBOURINE", "CLOSED HAT", "LONG HAT", "CRASH", "RIDE", "ACCENT"},
    {"KICK 1", "KICK 2", "SNARE 1", "SNARE 2", "SNARE 3", "TOM 1", "TOM 2", "TOM 3", "TOM 4", "TOM 5", "BOOM",
     "HAT", "OPEN HAT", "CLICK", "RIM", "ACCENT"},
    {"FM KICK 1", "FM KICK 2", "FM SNARE 1", "FM SNARE 2", "FM LOW TOM", "FM MID TOM", "FM HI TOM", "WOODBLOCK",
     "BELL", "FM CLAP", "GLASS", "FM HAT", "FM OPEN HAT", "GONG", "FM RIDE", "ACCENT"}};
static const char *const T7_CODE_L[T7_NLAY][T7_NTRK] = {
    {"HBG", "LBG", "MHC", "OHC", "LCG", "HTB", "LTB", "HAG", "LAG", "CAB", "MRC", "SWH", "LWH", "QUI", "STC", "ACC"},
    {"BD1", "BD2", "SD1", "SD2", "LT", "MT", "HT", "RIM", "COW", "HCP", "TAM", "CH", "OH", "CRS", "RID", "ACC"},
    {"BD", "BD2", "SD", "SDL", "LT", "MT", "HT", "SST", "COW", "CLP", "TAM", "CH", "CHL", "CRS", "RID", "ACC"},
    {"BD1", "BD2", "SD1", "SD2", "SD3", "T1", "T2", "T3", "T4", "T5", "BOM", "HH", "OH", "CLK", "RIM", "ACC"},
    {"BD1", "BD2", "SD1", "SD2", "LT", "MT", "HT", "WD", "BEL", "CLP", "GLS", "HH", "OH", "GNG", "RID", "ACC"}};
/* the LCD's rows, top to bottom; each row holds one or two instruments (a: filled dot, b: ring) */
#define T7_ROWS 10u
static const char *const T7_ROW_NAME_L[T7_NLAY][T7_ROWS] = {
    {"QUI/CHIME", "WHISTLE", "CAB/MARAC", "AGOGO", "LO TIMBAL", "HI TIMBAL", "LOW CONGA", "HI CONGA",
     "BONGO", "ACCENT"},       /* (9 characters at most: the name square at 1.5x) */
    {"CRSH/RIDE", "HI-HAT", "CLAP/TAMB", "RIM/COW", "HI TOM", "MID TOM", "LOW TOM", "SNARE", "BASS DRUM",
     "ACCENT"},
    {"CRSH/RIDE", "HAT/LONG", "CLAP/TAMB", "STICK/COW", "HI TOM", "MID TOM", "LOW TOM", "SNARE",
     "KICK", "ACCENT"},
    {"CLICK/RIM", "HAT/OPEN", "TOM5/BOOM", "TOM 3/4", "TOM 2", "TOM 1", "SNARE 3", "SNARE 1/2", "KICK",
     "ACCENT"},
    {"GONG/RIDE", "FM HAT", "CLP/GLASS", "WOOD/BELL", "HI TOM", "MID TOM", "LOW TOM", "SNARE", "KICK",
     "ACCENT"}};
#include "drummatic_synth.h"   /* the synth kits: no samples (T7_SYN, T7_NSYN) */
/* the kits: the sample kits (gen_samples.py TR7_KITS; none in the public build) then the synth kits */
#define T7_NKITS (TR7_NKIT + T7_NSYN)
static uint32_t t7_lay(uint32_t k)
{
    return k < TR7_NKIT ? TR7_KIT_LAYOUT[k] : T7_SYN_LAY[(k - TR7_NKIT) % T7_NSYN];
}
#define T7_NUSR 4u                  /* the user kits: after the sound kits (kit list keys 5..8) */
#define T7_NLIST (T7_NKITS + T7_NUSR)
static uint32_t t7_kit_lay(uint32_t k);
static const char *t7_kit_name(uint32_t k);
#define T7_LAYOUT (t7_kit_lay(t7.kit))
#define T7_GROUP T7_GROUP_L[T7_LAYOUT]
#define T7_NAME T7_NAME_L[T7_LAYOUT]
#define T7_CODE T7_CODE_L[T7_LAYOUT]
#define T7_ROW_NAME T7_ROW_NAME_L[T7_LAYOUT]
#define T7_ORANGE RGB(0xF2, 0x8C, 0x28) /* DRUMS: orange */
#define T7_LINN RGB(0xA0, 0x6A, 0x38)   /* the LinnDrum's: woodgrain brown */
#define T7_SDS RGB(0x2E, 0xB1, 0xE3)    /* SDS: baby blue */
#define T7_FM RGB(0xFF, 0xFF, 0xFF)     /* FM: white */
/* each machine's accent: the STEP strip on top and its name in the kit list; the screen stays light grey */
#define T7_LAY_TAG(l) ((l) == 1u ? T7_ORANGE : (l) == 2u ? T7_LINN : (l) == 3u ? T7_SDS : (l) == 4u ? T7_FM : T7_BLUE)
#define T7_TOP T7_LAY_TAG(T7_LAYOUT)
#define T7_BG RGB(0xFF, 0xEF, 0xC4)   /* the screen: warm cream (#FFEFC4) */
static const int8_t T7_ROW_A[T7_ROWS] = {13, 11, 9, 7, 6, 5, 4, 2, 0, 15};
static const int8_t T7_ROW_B[T7_ROWS] = {14, 12, 10, 8, -1, -1, -1, 3, 1, -1};

typedef struct {
    uint32_t pos, frac;             /* ADPCM position (samples), fraction Q16 */
    int32_t pred, idx;              /* ADPCM state */
    int32_t prev, cur;              /* interpolation */
    uint32_t inc;                   /* Q16 per output sample */
    int32_t gain;                   /* Q15 */
    uint32_t end;                   /* DECAY: the sample stops here */
    uint32_t fstart, fk;            /* .. fades out from fstart, Q24 per sample */
    int32_t lp, lpa;                /* FILTER: one-pole low-pass state, coefficient Q15 (32767: open) */
    int8_t inst;                    /* -1 idle */
    uint8_t rev;                    /* played backwards (OP4) */
    int16_t blkn;                   /* .. the block decoded in t7_blk (-1 none) */
    uint8_t zi;                     /* its zone, from TR7_Z0 (the kit's at the hit) */
    /* the synth (drummatic_synth.h): a voice of a synth kit */
    uint8_t syn, wave, nmode, burst, bn, cc;
    uint32_t ph, mph, binc, sinc, minc0, oinc, minc, mtp[6], mi[6], t, bnext, bsp, rnd;
    int32_t ae, ne, ak, nk, pe, pk, ie, ik, imax, fmi;   /* envelopes Q30 (amp, noise), Q15 (pitch, FM index) */
    int32_t ac, astep, nc, nstep;                     /* .. amp / noise per sample, Q22, ramped over 32 samples */
    int32_t nl, ml, nfull, a1, a2, a3, kq, ic1, ic2;    /* the noise / metal mix, the filter */
    uint8_t fmr;
    uint8_t sds, bup;               /* an SDS-800 voice (t7_sds); its bend goes up */
    int32_t fe, fek, fp8, fsw8, bal, skin, ce;  /* SDS: filter sweep env (Q15) and its decay, filter Q8 codes, mix, click env */
    uint32_t cph, cinc, cinc0;      /* .. the click's oscillator */
    int32_t ev, ec, est, eat;       /* ADSR (ENV page 3): the level Q30, per sample Q30 and its step, attack's step */
    uint16_t egate;                 /* .. blocks to the release (one step) */
    uint8_t eon, eph, ed, esl, er;  /* .. on, the phase (0 A, 1 D/S, 2 R), D code, S 0..30, R code (30: none) */
} t7_voice_t;
static int16_t t7_blk[9][TR7_SEEK_N] __attribute__((section(".pool")));   /* REVERSE: a voice's block, decoded forwards */

/* a user kit: every key's sound (a sound kit's) and its knobs, saved from the kit screen (SAVE + key 5..8) */
typedef struct {
    uint8_t used, base;             /* base: the sound kit it was made from (the names, the colour) */
    uint8_t src_kit[T7_INST], src_snd[T7_INST], level[T7_INST], decay[T7_INST], cut[T7_INST];
    int8_t tune[T7_INST];
    uint8_t syn[T7_INST][4];
} t7_ukit_t;

static struct {
    uint8_t on;                     /* the mode is up */
    uint8_t playing;
    uint8_t sel;                    /* the selected track 0..15 */
    uint8_t pat;                    /* the pattern playing / edited */
    uint8_t next_pat;               /* the pattern to switch to at the bar */
    uint8_t shuffle;                /* 0..6 (the 727's SHUFFLE) */
    int16_t bpm;                    /* 40..250 */
    uint8_t level[T7_INST];         /* 1..100 (60: unity; above: louder) */
    int8_t tune[T7_INST];           /* semitones -50..+50 */
    uint8_t decay[T7_INST];         /* 1..100 (60: the kit's sound / the whole sample; above: longer) */
    uint8_t cut[T7_INST];           /* 1..100 (100: open) */
    uint8_t mvol, mdec, mcut;       /* KNOB 1..4 without EDIT: the whole mix's VOL DEC CUT (60 60 100: as is) */
    int8_t mpit;                    /* .. and PIT (0: as is) */
    uint8_t ready;
    uint8_t save_due;               /* SAVE while playing: written at the stop */
    uint32_t saved_crc;             /* the store as it is in flash (the unsaved mark) */
    uint8_t bank;                   /* the bank in steps[] (A..D; only one in RAM, the others in flash) */
    uint32_t bank_crc;              /* banks B..D: steps[] as in flash (the unsaved mark) */
    uint16_t steps[T7_NPAT][T7_NTRK];   /* bit s = step s on: the bank's 64 patterns */
    volatile uint8_t step;          /* the step playing */
    volatile uint8_t tick;          /* + 1 per step (the UI redraws) */
    volatile int8_t audition;       /* main loop -> ISR: an instrument to play now (-1 none) */
    uint32_t spos;                  /* into the step, Q12 samples (the record's speed adds) */
    uint8_t dirty, force;           /* the screen needs a redraw / a full one */
    uint8_t drawn_tick, drawn_sel_mode;
    uint32_t rec_t0;                /* REC held since */
    uint32_t msg_t;                 /* a message's frames left */
    uint32_t bank_t;                /* the bank box's frames left (over everything) */
    char msg[24];
    t7_voice_t v[T7_NGRP];
    /* FX (the black keys, the FX page) */
    uint8_t fxpage;                 /* FX: the knobs are the effects' */
    uint8_t kitpage;                /* LFO: the kit list (white keys 1.. / KNOB 1 pick) */
    uint8_t gating, gate_now;       /* GATE: the top black key held; the next hit's gate (0: one step) */
    uint32_t gate_crc;              /* .. the bank's gates as saved */
    uint8_t editon;                 /* EDIT: a latch (on: keys pick the voice, KNOB 1..4 edit it) */
    uint8_t synpage;                /* ENV: the knobs are the synth sound's SNAP SWEEP FM COLOR */
    uint8_t syn[T7_INST][4];        /* each key's synth knobs, 0..30 (15: the kit's sound) */
    uint8_t syn2[T7_INST][4];       /* .. the second ENV page (the SDS voices: 3RD CLICK SENS) */
    uint8_t usyn2[T7_NUSR][T7_INST][4];   /* .. the user kits' */
    uint8_t adsr[T7_INST][4];       /* ENV page 3: A D S R, 0..30 (0 15 30 30: the sound as is) */
    uint8_t uadsr[T7_NUSR][T7_INST][4];   /* .. the user kits' */
    t7_ukit_t ukit[T7_NUSR];        /* the user kits */
    uint8_t storing;                /* the kit screen's SAVE: the next key 5..8 stores the sounds there */
    uint8_t kit;                    /* the sample kit (gen_samples.py TR7_KITS): the layout, names, colour */
    uint8_t src_kit[T7_INST], src_snd[T7_INST];   /* each key's sound: kit, sound (mix and match; a kit pick resets) */
    uint8_t picking;                /* the top black key held: the sound picker */
    volatile int8_t want_vinyl;     /* main -> ISR: OP5 held +1, OP4 held -1, else 0 */
    int32_t vr;                     /* ISR: the record's speed, Q12 (4096 = normal, < 0 backwards) */
    uint8_t kick;                   /* ISR: PLAY: play step 1 now */

    uint8_t crush_on, verb_on, solo, dly_on;   /* PIT GLO MONO POLY */
    uint8_t fp[7][4];               /* each effect's 4 knobs (T7_FXP), set from the defaults at init */
    uint8_t ffocus;                 /* the effect the FX page's knobs edit (its key last touched) */
    uint8_t tape_was;               /* ISR: the speed comes back from a tape stop (SPIN UP, not RETURN) */
    int32_t tlp, olp;               /* ISR: TAPE's DARK low-pass, SOLO's others' low-pass */
    int32_t chold;                  /* ISR: CRUSH's held sample, its count */
    uint32_t ccnt;
    volatile uint8_t want_stut;     /* main -> ISR: the stutter wanted (PF_R8..; PF_N none), tape held */
    volatile uint8_t want_tape;
    uint8_t stut, tape;             /* ISR: as pressed in perform.c */
    uint32_t stut_ord[3];           /* the OP1..3 press order: the last held plays */
} t7 = {.vr = 4096, .want_stut = PF_N, .stut = PF_N, .ffocus = 0,
        .on = 1, .bpm = 120, .audition = -1, .force = 1,
        .level = {48, 48, 48, 48, 48, 48, 48, 48, 48, 44, 44, 40, 40, 48, 44},
        .decay = {60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60},
        .cut = {100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100},
        .mvol = 60, .mdec = 60, .mcut = 100};

static uint32_t t7_kit_lay(uint32_t k)                 /* a kit list entry's layout (names, groups, colour) */
{
    if (k < T7_NKITS)
        return t7_lay(k);
    return t7_lay(t7.ukit[(k - T7_NKITS) % T7_NUSR].base % T7_NKITS);
}
static const char *t7_kit_name(uint32_t k)
{
    static const char *const UN[T7_NUSR] = {"USER 1", "USER 2", "USER 3", "USER 4"};
    static const char *const EN[T7_NUSR] = {"EMPTY 5", "EMPTY 6", "EMPTY 7", "EMPTY 8"};
    if (k < TR7_NKIT)
        return TR7_KIT_NAME[k];
    if (k < T7_NKITS)
        return T7_SYN_NAME[(k - TR7_NKIT) % T7_NSYN];
    k = (k - T7_NKITS) % T7_NUSR;
    return t7.ukit[k].used ? UN[k] : EN[k];
}

/* FILTER cut-off 0..15: one-pole coefficients, 150 Hz .. 19 kHz in half octaves, 15 open */
static const int32_t T7_LPA[16] = {693, 975, 1371, 1922, 2685, 3732, 5150, 7039, 9492, 12564, 16231, 20310,
                                   24424, 28032, 30644, 32767};
static int32_t t7_lpa30(uint32_t c)                    /* 0..30: the half steps between */
{
    c = c > 30u ? 30u : c;
    return (T7_LPA[c >> 1] + T7_LPA[(c + 1u) >> 1]) / 2;
}

#include "drummatic_patterns.h"   /* tools/gen_patterns.py: T7_FACTORY, T7_PAT_NAME */

/* the 64 factory patterns (A: Afro-Cuban, B: Brazil / Latin, C: dance, D: solos, breaks, fills) */
static void t7_factory(void)                           /* the bank's factory patterns */
{
    memcpy(t7.steps, T7_FACTORY[t7.bank * T7_NPAT], sizeof t7.steps);
}

static void t7_say(const char *s)
{
    str_cpy(t7.msg, s, sizeof t7.msg);
    t7.msg_t = 60u;
    t7.dirty = 1;
}

static void t7_init(void);

/* ------------------------------------------------------------------ flash --- */
/* one storage.c object, Hortator's project slot D (Hortator's pages are not reachable any more): A/B copies, CRC */
#define T7_OBJ (OBJ_PROJECT0 + 3u)
#define T7_MAGIC 0x37323754u        /* "T727" */
typedef struct {
    uint32_t magic;
    uint16_t version, bpm;
    uint8_t shuffle, pat, kit, bank;               /* (bank: version 7) */
    uint8_t level[T7_INST], decay[T7_INST], cut[T7_INST];
    int8_t tune[T7_INST];
    uint16_t steps[T7_NPAT][T7_NTRK];               /* bank A's (B..D: an object each, T7_BOBJ) */
    uint8_t src_kit[T7_INST], src_snd[T7_INST];   /* version 3: each key's sound (a version 2 store ends before) */
    uint8_t syn[T7_INST][4];                       /* version 4: the synth knobs */
    t7_ukit_t ukit[T7_NUSR];                       /* version 6: the user kits (and no sample kits) */
    uint8_t syn2[T7_INST][4];                      /* version 8: the second ENV page's knobs */
    uint8_t usyn2[T7_NUSR][T7_INST][4];            /* .. the user kits' */
    uint8_t mvol, mdec, mcut;                      /* version 11: the master knobs */
    int8_t mpit;
    uint8_t adsr[T7_INST][4];                      /* version 12: ADSR */
    uint8_t uadsr[T7_NUSR][T7_INST][4];
} t7_store_t;
#define T7_STORE_V11 ((int)((char *)&t7_st.adsr[0][0] - (char *)&t7_st))
#define T7_STORE_V10 ((int)((char *)&t7_st.mvol - (char *)&t7_st))
#define T7_STORE_V7 ((int)((char *)&t7_st.syn2[0][0] - (char *)&t7_st))
#define T7_STORE_V5 ((int)((char *)&t7_st.ukit[0] - (char *)&t7_st))
#define T7_STORE_V3 ((int)((char *)&t7_st.syn[0][0] - (char *)&t7_st))
#define T7_STORE_V2 ((int)((char *)&t7_st.src_kit[0] - (char *)&t7_st))
_Static_assert(sizeof(t7_store_t) <= ST_PAYLOAD_MAX, "the 727 bank fits one storage object");
static t7_store_t t7_st;
/* GATE (the top black key held + a white key, held): each step's gate, a nibble, 0 = one step (as before), 1..15 =
 * quarter steps; the bank's in .pool, saved in two objects per bank (Hortator's lock / variation slots, unused here) */
static uint8_t t7_gate[T7_NPAT][T7_INST][8] __attribute__((section(".pool"), aligned(4)));
#define t7_swap (*(uint16_t (*)[T7_NPAT][T7_NTRK])(void *)t7_gate)   /* (store 13's bank swap: the gates' room, loaded after) */
static uint32_t t7_gk_t0[16] __attribute__((section(".pool")));                /* GATE: when each key went down */
#define T7_GOBJ(b, h) (OBJ_LOCKS0 + (b) * 2u + (h))
_Static_assert(sizeof t7_gate == 2u * 3840u && 3840u <= ST_PAYLOAD_MAX, "a bank's gates: two objects");
#define T7_BOBJ(b) (OBJ_PROJECT0 + (b) - 1u)   /* banks B..D: Hortator's project slots A..C, their 64 patterns raw */

static uint32_t t7_bank_crc(void)
{
    return st_crc32(t7.steps, sizeof t7.steps);
}

static void t7_gate_load(uint32_t b)                   /* the bank's gates (none saved: every step one step) */
{
    if (!flash_ok || st_load(T7_GOBJ(b, 0u), t7_gate[0], 3840u) != 3840 ||
        st_load(T7_GOBJ(b, 1u), t7_gate[T7_NPAT / 2u], 3840u) != 3840)
        memset(t7_gate, 0, sizeof t7_gate);
    t7.gate_crc = st_crc32(t7_gate, sizeof t7_gate);
}

static int t7_gate_save(void)                          /* 0: saved (or nothing new) */
{
    uint32_t c = st_crc32(t7_gate, sizeof t7_gate);
    if (c == t7.gate_crc)
        return 0;
    if (st_save(T7_GOBJ(t7.bank, 0u), t7_gate[0], 3840u) || st_save(T7_GOBJ(t7.bank, 1u), t7_gate[T7_NPAT / 2u], 3840u))
        return 1;
    t7.gate_crc = c;
    return 0;
}

static uint32_t t7_gate_get(uint32_t pat, uint32_t inst, uint32_t step)
{
    return (t7_gate[pat][inst][step >> 1] >> ((step & 1u) * 4u)) & 15u;
}

static void t7_gate_set(uint32_t pat, uint32_t inst, uint32_t step, uint32_t g)
{
    uint8_t *b = &t7_gate[pat][inst][step >> 1];
    uint32_t sh = (step & 1u) * 4u;
    *b = (uint8_t)((*b & ~(15u << sh)) | ((g & 15u) << sh));
}

static void t7_pack(t7_store_t *d)
{
    memset(d, 0, (uint32_t)((char *)d->steps - (char *)d));   /* (steps: bank A's, kept while another bank is in RAM) */
    d->magic = T7_MAGIC;
    d->version = 13;                                 /* 2: factory patterns; 3: sounds; 4: synth; 5: knobs 0..30; 6: user kits; 7: banks; 8: SDS knobs; 9: SDS kit 1; 10: knobs 1..100; 11: master knobs; 12: ADSR; 13: banks A B swapped, gates */
    d->bpm = (uint16_t)t7.bpm;
    d->shuffle = t7.shuffle;
    d->pat = t7.next_pat;
    d->bank = t7.bank;
    d->kit = t7.kit;   /* (the sounds below: the kit's, as edited) */
    memcpy(d->level, t7.level, sizeof d->level);
    memcpy(d->decay, t7.decay, sizeof d->decay);
    memcpy(d->cut, t7.cut, sizeof d->cut);
    memcpy(d->tune, t7.tune, sizeof d->tune);
    if (!t7.bank)
        memcpy(d->steps, t7.steps, sizeof d->steps);
    memcpy(d->src_kit, t7.src_kit, sizeof d->src_kit);
    memcpy(d->src_snd, t7.src_snd, sizeof d->src_snd);
    memcpy(d->syn, t7.syn, sizeof d->syn);
    memcpy(d->ukit, t7.ukit, sizeof d->ukit);
    memcpy(d->syn2, t7.syn2, sizeof d->syn2);
    memcpy(d->usyn2, t7.usyn2, sizeof d->usyn2);
    d->mvol = t7.mvol;
    d->mdec = t7.mdec;
    d->mcut = t7.mcut;
    d->mpit = t7.mpit;
    memcpy(d->adsr, t7.adsr, sizeof d->adsr);
    memcpy(d->uadsr, t7.uadsr, sizeof d->uadsr);
}

/* a key's sound is an SDS-800 voice (the SDS kit's) */
static int t7_is_sds(uint32_t i)
{
    return i < T7_INST && t7.src_kit[i] >= TR7_NKIT && (t7.src_kit[i] - TR7_NKIT) % T7_NSYN == T7_SDS_KIT;
}

/* a kit picked: every key takes that kit's sound */
static void t7_say(const char *s);
static void t7_set_kit(uint32_t k)
{
    uint32_t i;
    if (k >= T7_NKITS && k < T7_NLIST) {               /* a user kit: its sounds and knobs */
        const t7_ukit_t *u = &t7.ukit[k - T7_NKITS];
        if (!u->used) {
            t7_say("EMPTY: SAVE + KEY");
            return;
        }
        t7.kit = (uint8_t)k;
        memcpy(t7.src_kit, u->src_kit, sizeof t7.src_kit);
        memcpy(t7.src_snd, u->src_snd, sizeof t7.src_snd);
        memcpy(t7.level, u->level, sizeof t7.level);
        memcpy(t7.decay, u->decay, sizeof t7.decay);
        memcpy(t7.cut, u->cut, sizeof t7.cut);
        memcpy(t7.tune, u->tune, sizeof t7.tune);
        memcpy(t7.syn, u->syn, sizeof t7.syn);
        memcpy(t7.syn2, t7.usyn2[k - T7_NKITS], sizeof t7.syn2);
        memcpy(t7.adsr, t7.uadsr[k - T7_NKITS], sizeof t7.adsr);
        return;
    }
    t7.kit = (uint8_t)(k < T7_NKITS ? k : 0u);
    for (i = 0; i < T7_INST; i++) {
        t7.src_kit[i] = t7.kit;
        t7.src_snd[i] = (uint8_t)i;
    }
}

/* the kit list's knobs: the next kit, past the empty user kits */
static void t7_kit_step(int32_t d)
{
    int32_t k = t7.kit;
    while (d) {
        int32_t s = d > 0 ? 1 : -1, n = k + s;
        while (n >= (int32_t)T7_NKITS && n < (int32_t)T7_NLIST && !t7.ukit[n - (int32_t)T7_NKITS].used)
            n += s;
        if (n < 0 || n >= (int32_t)T7_NLIST)
            break;
        k = n;
        d -= s;
    }
    if (k != t7.kit)
        t7_set_kit((uint32_t)k);
}

/* SAVE + key 5..8 on the kit screen: the sounds as they are, a user kit */
static void t7_save(void);
static void t7_store_kit(uint32_t u)
{
    static const char *const M[T7_NUSR] = {"USER 1 SAVED", "USER 2 SAVED", "USER 3 SAVED", "USER 4 SAVED"};
    t7_ukit_t *d = &t7.ukit[u];
    d->base = (uint8_t)(t7.kit < T7_NKITS ? t7.kit : t7.ukit[(t7.kit - T7_NKITS) % T7_NUSR].base);
    memcpy(d->src_kit, t7.src_kit, sizeof d->src_kit);
    memcpy(d->src_snd, t7.src_snd, sizeof d->src_snd);
    memcpy(d->level, t7.level, sizeof d->level);
    memcpy(d->decay, t7.decay, sizeof d->decay);
    memcpy(d->cut, t7.cut, sizeof d->cut);
    memcpy(d->tune, t7.tune, sizeof d->tune);
    memcpy(d->syn, t7.syn, sizeof d->syn);
    memcpy(t7.usyn2[u], t7.syn2, sizeof t7.usyn2[u]);
    memcpy(t7.uadsr[u], t7.adsr, sizeof t7.uadsr[u]);
    d->used = 1;
    t7.kit = (uint8_t)(T7_NKITS + u);
    t7_save();
    if (!t7.playing)
        t7_say(M[u]);
}

static uint32_t t7_crc(void)
{
    t7_pack(&t7_st);
    return st_crc32(&t7_st, sizeof t7_st);
}

static int t7_load(void)                               /* 1: the bank came from flash */
{
    uint32_t i;
    int migr;
    int n = flash_ok ? st_load(T7_OBJ, &t7_st, sizeof t7_st) : -1;
    if ((n != (int)sizeof t7_st && n != T7_STORE_V11 && n != T7_STORE_V10 && n != T7_STORE_V7 && n != T7_STORE_V5 && n != T7_STORE_V3 && n != T7_STORE_V2) || t7_st.magic != T7_MAGIC)
        return 0;
    if (n == T7_STORE_V5 && t7_st.version > 5)
        t7_st.version = 5;
    if (n == T7_STORE_V7 && t7_st.version > 7)
        t7_st.version = 7;
    if (n == T7_STORE_V10 && t7_st.version > 10)
        t7_st.version = 10;
    if (n == T7_STORE_V11 && t7_st.version > 11)
        t7_st.version = 11;
    if (t7_st.version >= 12) {                         /* ADSR */
        for (i = 0; i < sizeof t7.adsr; i++)
            ((uint8_t *)t7.adsr)[i] = (uint8_t)clamp(((const uint8_t *)t7_st.adsr)[i], 0, 30);
        for (i = 0; i < sizeof t7.uadsr; i++)
            ((uint8_t *)t7.uadsr)[i] = (uint8_t)clamp(((const uint8_t *)t7_st.uadsr)[i], 0, 30);
    }
    if (t7_st.version >= 11) {                         /* the master knobs */
        t7.mvol = (uint8_t)clamp(t7_st.mvol, 1, 100);
        t7.mdec = (uint8_t)clamp(t7_st.mdec, 1, 100);
        t7.mcut = (uint8_t)clamp(t7_st.mcut, 1, 100);
        t7.mpit = (int8_t)clamp(t7_st.mpit, -50, 50);
    }
    if (t7_st.version >= 8) {                          /* the second ENV page's knobs */
        for (i = 0; i < sizeof t7.syn2; i++)
            ((uint8_t *)t7.syn2)[i] = (uint8_t)clamp(((const uint8_t *)t7_st.syn2)[i], 0, 30);
        for (i = 0; i < sizeof t7.usyn2; i++)
            ((uint8_t *)t7.usyn2)[i] = (uint8_t)clamp(((const uint8_t *)t7_st.usyn2)[i], 0, 30);
    }
    if (t7_st.version >= 6) {
        memcpy(t7.ukit, t7_st.ukit, sizeof t7.ukit);
        for (i = 0; i < T7_NUSR * T7_INST; i++) {      /* (a damaged slot: its sounds back in range) */
            t7_ukit_t *u = &t7.ukit[i / T7_INST];
            uint32_t j = i % T7_INST, q;
            u->src_kit[j] %= T7_NKITS;
            u->src_snd[j] %= T7_INST;
            if (t7_st.version < 10) {                  /* saved with 0..50 (30 normal): 1..100 (60 normal) */
                u->level[j] = (uint8_t)clamp(u->level[j] * 2, 1, 100);
                u->decay[j] = (uint8_t)clamp(u->decay[j] * 2, 1, 100);
                u->cut[j] = (uint8_t)clamp(u->cut[j] * 100 / 30, 1, 100);
            }
            u->level[j] = (uint8_t)clamp(u->level[j], 1, 100);
            u->decay[j] = (uint8_t)clamp(u->decay[j], 1, 100);
            u->cut[j] = (uint8_t)clamp(u->cut[j], 1, 100);
            u->tune[j] = (int8_t)clamp(u->tune[j], -50, 50);
            for (q = 0; q < 4u; q++)
                u->syn[j][q] = (uint8_t)clamp(u->syn[j][q], 0, 30);
        }
    } else {                                           /* saved with sample kits (0..3) and synth kits (4..7) */
        static const uint8_t OLD[8] = {0, 1, 1, 2, 0, 1, 2, 3};   /* 727 LATIN, 707 / Linn DRUMS, SDS7 ANALOG */
        t7_st.kit = OLD[t7_st.kit & 7u];
        for (i = 0; i < T7_INST; i++)
            t7_st.src_kit[i] = OLD[t7_st.src_kit[i] & 7u];
    }
    if (t7_st.version < 9) {                           /* saved with LATIN DRUMS ANALOG FM: now SDS LATIN DRUMS FM */
        static const uint8_t NEW[4] = {1, 2, 0, 3};
        if (t7_st.kit < T7_NKITS)
            t7_st.kit = NEW[t7_st.kit];
        for (i = 0; i < T7_INST; i++)
            t7_st.src_kit[i] = NEW[t7_st.src_kit[i] % T7_NKITS];
        for (i = 0; i < T7_NUSR * T7_INST; i++) {
            t7_ukit_t *u = &t7.ukit[i / T7_INST];
            u->src_kit[i % T7_INST] = NEW[u->src_kit[i % T7_INST] % T7_NKITS];
            if (!(i % T7_INST))
                u->base = NEW[u->base % T7_NKITS];
        }
    }
    if (n == T7_STORE_V3)
        t7_st.version = 3;
    if (t7_st.version >= 4)
        for (i = 0; i < T7_INST * 4u; i++)
            t7.syn[i / 4u][i % 4u] = (uint8_t)clamp(t7_st.syn[i / 4u][i % 4u] * (t7_st.version < 5 ? 2 : 1), 0, 30);
    if (n == T7_STORE_V2)
        t7_st.version = 2;                             /* (no sources stored: the kit's) */
    t7.bpm = (int16_t)clamp(t7_st.bpm, 40, 250);
    t7.shuffle = (uint8_t)clamp(t7_st.shuffle, 0, 6);
    t7.pat = t7.next_pat = (uint8_t)(t7_st.pat % T7_NPAT);
    t7_set_kit(t7_st.kit < T7_NKITS ? t7_st.kit : 0u);
    t7.kit = (uint8_t)(t7_st.kit < T7_NLIST ? t7_st.kit : 0u);   /* (a user kit: the sounds below as saved) */
    if (t7_st.version >= 3)
        for (i = 0; i < T7_INST; i++)
            if (t7_st.src_kit[i] < T7_NKITS && t7_st.src_snd[i] < T7_INST) {
                t7.src_kit[i] = t7_st.src_kit[i];
                t7.src_snd[i] = t7_st.src_snd[i];
            }
    for (i = 0; i < T7_INST; i++) {
        uint32_t x2 = t7_st.version < 5 ? 2u : 1u;     /* saved with knobs 0..15: doubled */
        uint32_t lv = t7_st.level[i] * x2, dc = t7_st.decay[i] * x2, ct = t7_st.cut[i] * x2;
        if (t7_st.version < 10) {                      /* saved with 0..50 (30 normal): 1..100 (60 normal) */
            lv *= 2u;
            dc *= 2u;
            ct = ct * 100u / 30u;
        }
        t7.level[i] = (uint8_t)clamp((int32_t)lv, 1, 100);
        t7.decay[i] = (uint8_t)clamp((int32_t)dc, 1, 100);
        t7.cut[i] = (uint8_t)clamp((int32_t)ct, 1, 100);
        t7.tune[i] = (int8_t)clamp(t7_st.tune[i], -50, 50);
    }
    memcpy(t7.steps, t7_st.steps, sizeof t7.steps);   /* bank A (saved before version 7: the LATIN bank's) */
    if (t7_st.version < 2) {                           /* saved before the factory bank: its empty patterns get it */
        uint32_t pt, k, used;
        for (pt = 0; pt < T7_NPAT; pt++) {
            for (k = used = 0; k < T7_NTRK; k++)
                used |= t7.steps[pt][k];
            if (!used)
                memcpy(t7.steps[pt], T7_FACTORY[pt], sizeof t7.steps[pt]);
        }
    }
    migr = t7_st.version < 13;
    {                 /* saved with A LATIN, B DRUMS: now A DRUMS, B LATIN (swapped) */
        if (migr) {
            if (!flash_ok || st_load(T7_BOBJ(1u), t7_swap, sizeof t7_swap) != (int)sizeof t7_swap)
                memcpy(t7_swap, T7_FACTORY[0], sizeof t7_swap);   /* (B never saved: DRUMS' factory) */
            if (flash_ok)
                st_save(T7_BOBJ(1u), t7.steps, sizeof t7.steps);  /* the old A: now B */
            memcpy(t7.steps, t7_swap, sizeof t7.steps);
            if (t7_st.bank < 2u)
                t7_st.bank ^= 1u;
            t7_st.version = 13;
        }
        memcpy(t7_st.steps, t7.steps, sizeof t7_st.steps);
    }
    if (t7_st.version >= 7 && t7_st.bank % T7_NBANK) {   /* another bank: its own object */
        t7.bank = (uint8_t)(t7_st.bank % T7_NBANK);
        if (st_load(T7_BOBJ(t7.bank), t7.steps, sizeof t7.steps) != (int)sizeof t7.steps)
            t7_factory();
    }
    t7_gate_load(t7.bank);
    t7.bank_crc = t7_bank_crc();
    if (migr && flash_ok) {                            /* the swap saved now: never swapped twice */
        t7_pack(&t7_st);
        st_save(T7_OBJ, &t7_st, sizeof t7_st);
    }
    return 1;
}

static void t7_say(const char *s);
static void t7_save(void)
{
    uint32_t c;
    if (t7.playing) {                                  /* flash writes stall the sound: at the stop */
        t7.save_due = 1;
        t7_say("SAVES AT STOP");
        return;
    }
    t7.save_due = 0;
    if (!flash_ok) {
        t7_say("NO FLASH");
        return;
    }
    c = t7_crc();
    if (st_save(T7_OBJ, &t7_st, sizeof t7_st) || (t7.bank && st_save(T7_BOBJ(t7.bank), t7.steps, sizeof t7.steps)) ||
        t7_gate_save()) {
        t7_say("SAVE ERROR");
        return;
    }
    t7.saved_crc = c;
    t7.bank_crc = t7_bank_crc();
    t7_say("SAVED");
}

static int t7_unsaved(void)
{
    return t7_crc() != t7.saved_crc || (t7.bank && t7_bank_crc() != t7.bank_crc) ||
           st_crc32(t7_gate, sizeof t7_gate) != t7.gate_crc;
}

/* SEL + OCT: the next bank (its 64 patterns into RAM; unsaved edits: saved first, stopped) */
static void t7_set_bank(uint32_t nb)
{
    nb %= T7_NBANK;
    if (nb == t7.bank)
        return;
    if (t7_unsaved()) {
        if (t7.playing) {
            t7_say("STOP + SAVE FIRST");
            return;
        }
        t7_save();
        if (t7_unsaved())
            return;
    }
    if (!t7.bank)
        memcpy(t7_st.steps, t7.steps, sizeof t7_st.steps);
    t7.bank = (uint8_t)nb;
    if (!nb)
        memcpy(t7.steps, t7_st.steps, sizeof t7.steps);
    else if (!flash_ok || st_load(T7_BOBJ(nb), t7.steps, sizeof t7.steps) != (int)sizeof t7.steps)
        t7_factory();
    t7_gate_load(nb);
    t7.bank_crc = t7_bank_crc();
    t7.saved_crc = t7_crc();                           /* (the bank moved: the main store's mark as it was) */
    t7.bank_t = 60u;                                   /* the big bank box, over everything */
    t7.dirty = 1;
}

/* ------------------------------------------------------------------ audio (ISR) --- */


/* ------------------------------------------------------------------ the synth engine --- */
/* one voice of a synth kit: a tone oscillator (pitch sweep, FM), a noise / metal path through a zero-delay
 * state-variable filter, exponential envelopes updated every 32 samples and ramped in between */
static void t7_adsr_block(t7_voice_t *v);

static void t7_syn_block(t7_voice_t *v, uint32_t av)
{
    uint32_t k;
    uint64_t inc;
    v->ae = (int32_t)(((int64_t)v->ae * v->ak) >> 16);
    v->ne = (int32_t)(((int64_t)v->ne * v->nk) >> 16);
    v->astep = ((v->ae >> 8) - v->ac) >> 5;
    v->nstep = ((v->ne >> 8) - v->nc) >> 5;
    t7_adsr_block(v);
    v->pe = (v->pe * v->pk) >> 16;
    v->ie = (int32_t)(((int64_t)v->ie * v->ik) >> 16);
    v->fmi = (v->imax * v->ie) >> 15;
    inc = (uint64_t)v->binc + (((uint64_t)v->sinc * (uint32_t)v->pe) >> 15);
    if (inc > 0x7FFFFFFFu)
        inc = 0x7FFFFFFFu;
    v->oinc = (uint32_t)((inc * av) >> 12);                      /* the record's speed */
    v->minc = v->fmr ? (uint32_t)(((uint64_t)v->oinc * v->fmr) >> 2) : (uint32_t)(((uint64_t)v->minc0 * av) >> 12);
    if (v->wave >= T7W_METAL)
        for (k = 0; k < 6u; k++)
            v->mi[k] = (uint32_t)(((((uint64_t)v->binc * T7S_HAT[k]) >> 16) * av) >> 12);
    if (v->ae < (1 << 14) && v->ne < (1 << 14) && v->ac < 64 && v->nc < 64 && v->bn >= v->burst)
        v->inst = -1;                                            /* -90 dB: done */
}

static int32_t t7_syn(t7_voice_t *v, uint32_t av)
{
    int32_t tone = 0, x, out;
    uint32_t p;
    if (!v->cc--) {
        v->cc = 31;
        t7_syn_block(v, av);
        if (v->inst < 0)
            return 0;
    }
    if (v->burst && v->bn < v->burst && ++v->t >= v->bnext) {  /* a clap: the noise again, a bit softer */
        v->ne = v->nfull - v->nfull / (2 * (int32_t)v->burst) * (int32_t)v->bn;
        v->nc = v->ne >> 8;
        v->bn++;
        v->bnext += v->bsp;
    }
    if (v->ac) {                                                 /* the tone */
        v->ph += v->oinc;
        v->mph += v->minc;
        p = v->ph + ((uint32_t)((int32_t)T7S_SIN[v->mph >> 24] * v->fmi) << 10);   /* FM: phase modulation */
        if (v->wave == T7W_SINE) {
            int32_t a = T7S_SIN[p >> 24], b = T7S_SIN[((p >> 24) + 1u) & 255u];
            tone = a + (((b - a) * (int32_t)((p >> 8) & 0xFFFFu)) >> 16);
        } else if (v->wave == T7W_TRI) {
            int32_t t = (int32_t)(p >> 15);
            tone = t < 65536 ? t - 32768 : 98303 - t;
        } else if (v->wave == T7W_SQR) {
            tone = (p >> 31) ? 20000 : -20000;
        }
        tone = (int32_t)(((int64_t)tone * v->ac) >> 22);
    }
    v->rnd ^= v->rnd << 13;                                      /* the noise, and the metal: into the filter */
    v->rnd ^= v->rnd >> 17;
    v->rnd ^= v->rnd << 5;
    x = (((int32_t)v->rnd >> 16) * v->nl) >> 8;
    if (v->ml) {
        uint32_t k, n = v->wave == T7W_BELL2 ? 2u : 6u;
        int32_t m = 0;
        for (k = 0; k < n; k++) {
            v->mtp[k] += v->mi[k];
            m += (v->mtp[k] >> 31) ? 1 : -1;
        }
        x += (m * (n == 2u ? 13000 : 5000) * v->ml) >> 8;
    }
    if (v->nc) {
        int32_t v1, v2, v3 = x - v->ic2;
        v1 = (int32_t)(((int64_t)v->a1 * v->ic1 + (int64_t)v->a2 * v3) >> 16);
        v2 = v->ic2 + (int32_t)(((int64_t)v->a2 * v->ic1 + (int64_t)v->a3 * v3) >> 16);
        v->ic1 = 2 * v1 - v->ic1;
        v->ic2 = 2 * v2 - v->ic2;
        if (v->nmode == T7N_LP)
            x = v2;
        else if (v->nmode == T7N_BP)
            x = (int32_t)(((int64_t)v1 * v->kq) >> 16);
        else
            x = x - (int32_t)(((int64_t)v1 * v->kq) >> 16) - v2;
        x = (int32_t)(((int64_t)x * v->nc) >> 22);
    } else {
        x = 0;
    }
    v->ac += v->astep;
    v->nc += v->nstep;
    if (v->ac < 0)
        v->ac = 0;
    if (v->nc < 0)
        v->nc = 0;
    out = tone + x;
    return clamp(out, -32767, 32767);
}

/* ADSR (ENV page 3), on a synth voice's output, every 32 samples (0.73 ms): A a linear rise (0: none,
 * else 2 ms * 1.32^A), D to S's level (the decay codes), S held for one step, then R to silence (30: none) */
static void t7_adsr_block(t7_voice_t *v)
{
    if (!v->eon)
        return;
    if (v->eph == 0u) {                                /* A */
        v->ev += v->eat;
        if (v->ev >= (1 << 30)) {
            v->ev = 1 << 30;
            v->eph = 1;
        }
    } else {
        int32_t sl = v->esl * ((1 << 30) / 30);
        if (v->eph == 1u)                              /* D, then S */
            v->ev = sl + (int32_t)(((int64_t)(v->ev - sl) * T7S_DK[v->ed]) >> 16);
        else                                           /* R */
            v->ev = (int32_t)(((int64_t)v->ev * T7S_DK[v->er]) >> 16);
    }
    if (v->egate && !--v->egate && v->er < 30u)
        v->eph = 2;
    v->est = (v->ev - v->ec) >> 5;
    if (v->eph == 2u && v->ev < (1 << 16))
        v->inst = -1;                                  /* released: done */
}

static void t7_adsr_hit(t7_voice_t *v, uint32_t inst)
{
    const uint8_t *a = t7.adsr[inst];
    uint32_t n = 2756u, i;                             /* A: 2 ms (2.756 blocks, x 1000) */
    v->eon = !(a[0] == 0u && a[2] == 30u && a[3] == 30u);   /* (as is: the sound alone) */
    v->ed = a[1];
    v->esl = a[2];
    v->er = a[3];
    v->egate = (uint16_t)(20672u / (uint32_t)clamp(t7.bpm, 40, 240));   /* one 16th, in blocks */
    if (t7.gate_now == 255u)
        v->egate = 0xFFFFu;                            /* GATE held live: until the key comes up */
    else if (t7.gate_now)
        v->egate = (uint16_t)(v->egate * t7.gate_now / 4u);   /* the step's gate, quarter steps */
    if (!v->egate)
        v->egate = 1;
    if (a[0]) {
        for (i = 1; i < a[0]; i++)
            n = n * 132u / 100u;
        n /= 1000u;
        v->eat = (1 << 30) / (int32_t)(n ? n : 1u);
        v->eph = 0;
        v->ev = v->ec = 0;
    } else {
        v->eph = 1;
        v->ev = v->ec = 1 << 30;
    }
    v->est = 0;
}

/* a key's PIT and DEC with the master knobs on top */
static int32_t t7_tun(uint32_t i) { return clamp((int32_t)t7.tune[i] + t7.mpit, -60, 60); }
static int32_t t7_dec(uint32_t i) { return clamp((int32_t)t7.decay[i] + (int32_t)t7.mdec - 60, 1, 120); }

/* a sound's pitch with the key's PIT (semitones), Hz Q16, at most 20 kHz */
static uint32_t t7_hz16(uint32_t hz, uint32_t inst)
{
    uint64_t f = (uint64_t)hz * pow2_q16(t7_tun(inst) * 16);
    return f > (20000ull << 16) ? 20000u << 16 : (uint32_t)f;
}

/* a hit on a synth kit's sound: the kit's sound, the key's knobs (VOL PIT DEC CUT, SNAP SWEEP FM COLOR) */
static void t7_syn_hit(t7_voice_t *v, const t7_syn_t *P, uint32_t inst)
{
    const uint8_t *kn = t7.syn[inst];
    int32_t ds = (60 - t7_dec(inst)) / 4, tl = P->tlev, nlv, sw, fi, nc, kq, g;
    int64_t den;
    uint32_t f16, r;
    /* the knobs add to the kit's sound (15 = as is), so they work on every sound, also one without noise, sweep
     * or FM of its own */
    int32_t k0 = (int32_t)kn[0] - 15, k1 = (int32_t)kn[1] - 15, k2 = (int32_t)kn[2] - 15, k3 = (int32_t)kn[3] - 15;
    nlv = clamp((int32_t)P->nlev + k0 * 14, 0, 255);              /* SNAP: the noise, louder ... */
    sw = clamp((int32_t)P->sweep + k1 * 2, 0, 48);                /* SWEEP: the pitch drop, 0..48 semitones */
    fi = clamp((int32_t)P->fmi + k2 * 14, 0, 255);                /* FM: the index (metal: its level) */
    nc = clamp((int32_t)P->ncut + k3, 0, 31);                     /* COLOR: the filter */
    v->syn = 1;
    v->sds = 0;
    v->wave = P->wave;
    v->nmode = P->nmode;
    v->fmr = (uint8_t)(P->fmr || k2 <= 0 ? P->fmr : 6);           /* (FM up on a sound without: ratio 1.5) */
    f16 = t7_hz16(P->freq, inst);                                /* Hz, Q16 */
    v->binc = (uint32_t)(((uint64_t)f16 * 97392u) >> 16);       /* 2^32 / 44100 per Hz */
    r = sw ? pow2_q16(sw * 16) : 65536u;
    {
        uint64_t si = r > 65536u ? ((uint64_t)v->binc * (r - 65536u)) >> 16 : 0;
        v->sinc = (uint32_t)(si > 0x7FFFFFFFu ? 0x7FFFFFFFu : si);
    }
    v->pe = 32767;
    v->pk = T7S_DK[clamp((int32_t)P->sdec - ds + (k1 > 0 ? k1 / 3 : 0), 0, 31)];   /* (SWEEP up: a longer drop) */
    v->minc0 = 681743u;                                          /* 7 Hz: the vibrato (FM ratio 0) */
    v->imax = fi;
    v->ie = 32767;
    v->ik = P->fmd ? T7S_DK[clamp((int32_t)P->fmd - ds, 0, 31)]
                   : P->fmi ? 65536 : T7S_DK[clamp((int32_t)P->tdec - ds, 0, 31)];   /* (added FM: dies with the tone) */
    if (v->wave >= T7W_METAL) {                                  /* metal: through the filter, the noise's env */
        tl = clamp(tl * kn[2] / 15, 0, 255);           /* (metal: FM is its level) */
        v->ml = tl;
        v->nl = nlv;
        v->nfull = (tl | nlv) ? 1 << 30 : 0;
        v->ae = 0;
    } else {
        v->ml = 0;
        v->nl = 255;
        v->nfull = nlv << 22;
        v->ae = tl << 22;
    }
    v->ne = v->nfull;
    v->ak = T7S_DK[clamp((int32_t)P->tdec - ds, 0, 31)];
    v->nk = T7S_DK[clamp((int32_t)P->ndec - ds + (k0 > 0 ? k0 / 2 : 0), 0, 31)];   /* ... and longer (SNAP up) */
    v->ac = v->ae >> 8;
    v->nc = v->ne >> 8;
    v->astep = v->nstep = 0;
    g = T7S_G[nc];                                               /* the filter: g, k (resonance), a1..a3 Q16 */
    kq = 131072 - (int32_t)(P->nq > 240u ? 240u : P->nq) * 512;
    den = 65536 + (((int64_t)g * (g + kq)) >> 16);
    v->a1 = (int32_t)(0xFFFFFFFFu / (uint32_t)den);   /* (den >= 65536: 32-bit) */
    v->a2 = (int32_t)(((int64_t)g * v->a1) >> 16);
    v->a3 = (int32_t)(((int64_t)g * v->a2) >> 16);
    v->kq = kq;
    v->ic1 = v->ic2 = 0;
    v->ph = v->mph = 0;
    memset(v->mtp, 0, sizeof v->mtp);
    v->burst = P->burst;
    v->bn = 1;
    v->bsp = (uint32_t)P->bsp * 44u;
    v->bnext = v->bsp;
    v->t = 0;
    if (!v->rnd)
        v->rnd = 0x2545F491u + inst;
    v->cc = 0;                                                   /* the first block now */
    v->pos = v->fstart = v->end = 0;                             /* (the sample's fade: off) */
}

/* ---- an SDS-800 channel (drummatic_synth.h T7_SDSV): tone + noise, balanced, through one swept low-pass,
 * one decay, a click on top; its envelopes and the filter's coefficients every 32 samples */
static void t7_sds_block(t7_voice_t *v, uint32_t av)
{
    uint64_t inc;
    int32_t c8, i, fr, g, den;
    v->ae = (int32_t)(((int64_t)v->ae * v->ak) >> 16);
    v->astep = ((v->ae >> 8) - v->ac) >> 5;
    t7_adsr_block(v);
    v->pe = (v->pe * v->pk) >> 16;                               /* BEND */
    inc = ((uint64_t)v->sinc * (uint32_t)v->pe) >> 15;
    inc = v->bup ? (inc < v->binc ? v->binc - inc : 0) : v->binc + inc;
    if (inc > 0x7FFFFFFFu)
        inc = 0x7FFFFFFFu;
    v->oinc = (uint32_t)((inc * av) >> 12);                      /* the record's speed */
    v->minc = (uint32_t)(((uint64_t)v->oinc * v->fmr) >> 2);    /* the second skin: with the bend */
    v->cinc = (uint32_t)(((uint64_t)v->cinc0 * av) >> 12);
    v->fe = (v->fe * v->fek) >> 16;                              /* FILTER SWEEP: closing again */
    c8 = v->fp8 + (int32_t)(((int64_t)v->fsw8 * v->fe) >> 15);
    c8 = clamp(c8, 0, 31 * 256);
    i = c8 >> 8;
    fr = c8 & 255;
    g = T7S_G[i] + (i < 31 ? ((T7S_G[i + 1] - T7S_G[i]) * fr) >> 8 : 0);
    den = 65536 + (int32_t)(((int64_t)g * (g + v->kq)) >> 16);
    v->a1 = (int32_t)(0xFFFFFFFFu / (uint32_t)den);
    v->a2 = (int32_t)(((int64_t)g * v->a1) >> 16);
    v->a3 = (int32_t)(((int64_t)g * v->a2) >> 16);
    if (v->ae < (1 << 14) && v->ac < 64 && !v->ce)
        v->inst = -1;                                            /* -90 dB: done */
}

static int32_t t7_sds(t7_voice_t *v, uint32_t av)
{
    int32_t tone, n, x, v1, v2, v3, y;
    uint32_t p;
    if (!v->cc--) {
        v->cc = 31;
        t7_sds_block(v, av);
        if (v->inst < 0)
            return 0;
    }
    v->ph += v->oinc;                                            /* TONE PITCH */
    p = v->ph;
    {
        int32_t a = T7S_SIN[p >> 24], b = T7S_SIN[((p >> 24) + 1u) & 255u];
        tone = a + (((b - a) * (int32_t)((p >> 8) & 0xFFFFu)) >> 16);
    }
    if (v->skin) {                                               /* SECOND SKIN */
        v->mph += v->minc;
        tone = (tone * (256 - v->skin) + T7S_SIN[v->mph >> 24] * v->skin) >> 8;
    }
    v->rnd ^= v->rnd << 13;
    v->rnd ^= v->rnd >> 17;
    v->rnd ^= v->rnd << 5;
    n = (int32_t)v->rnd >> 16;
    x = (tone * v->bal + n * (255 - v->bal)) >> 8;               /* NOISE-TONE BALANCE */
    v3 = x - v->ic2;                                             /* the filter (RESONANCE: kq) */
    v1 = (int32_t)(((int64_t)v->a1 * v->ic1 + (int64_t)v->a2 * v3) >> 16);
    v2 = v->ic2 + (int32_t)(((int64_t)v->a2 * v->ic1 + (int64_t)v->a3 * v3) >> 16);
    v->ic1 = 2 * v1 - v->ic1;
    v->ic2 = 2 * v2 - v->ic2;
    if (v->nmode == T7N_LP)
        x = v2;
    else if (v->nmode == T7N_BP)
        x = (int32_t)(((int64_t)v1 * v->kq) >> 16);
    else
        x = x - (int32_t)(((int64_t)v1 * v->kq) >> 16) - v2;
    x = clamp(x, -65535, 65535);
    y = (int32_t)(((int64_t)x * v->ac) >> 22);                   /* DECAY */
    v->ac += v->astep;
    if (v->ac < 0)
        v->ac = 0;
    if (v->ce) {                                                 /* CLICK: a short pulse at its pitch */
        v->cph += v->cinc;
        y += (v->cph >> 31) ? v->ce >> 8 : -(v->ce >> 8);
        v->ce -= (v->ce >> 7) + 1;
        if (v->ce < 0)
            v->ce = 0;
    }
    return clamp(y, -32767, 32767);
}

/* a hit on an SDS voice: the voice's settings, the key's knobs on them (15 = as is). VOL PIT DEC CUT, then ENV
 * page 1 FILTER SWEEP BEND BALANCE, page 2 the drum's own (CLICK PITCH / RESONANCE / 2ND SKIN), CLICK, SENS */
static void t7_sds_hit(t7_voice_t *v, const t7_sds_t *P, uint32_t inst, int acc)
{
    const uint8_t *a = t7.syn[inst], *b = t7.syn2[inst];
    int32_t ds = (60 - t7_dec(inst)) / 4, k3 = (int32_t)b[0] - 15;
    int32_t fp = clamp((int32_t)P->fp + (int32_t)a[0] - 15, 0, 31);
    int32_t fsw = clamp((int32_t)P->fsw + (int32_t)a[1] - 15, 0, 31);
    int32_t bend = clamp((int32_t)P->bend + ((int32_t)a[2] - 15) * 2, -36, 36);
    int32_t bal = clamp((int32_t)P->bal + ((int32_t)a[3] - 15) * 17, 0, 255);
    int32_t clv = clamp((int32_t)P->clv + ((int32_t)b[1] - 15) * 17, 0, 255);
    int32_t sens = clamp((int32_t)P->sens + ((int32_t)b[2] - 15) * 17, 0, 255);
    int32_t res = P->res, skin = P->skin, st, ab;
    uint32_t clk = P->clk, f16, r;
    if (P->type == T7D_BASS)                                     /* the third control: the drum's own */
        clk = (uint32_t)(((uint64_t)clk * pow2_q16(k3 * 32)) >> 16);   /* (2 semitones a step) */
    else if (P->type == T7D_SNARE)
        res = clamp(res + k3 * 16, 0, 240);
    else
        skin = clamp(skin + k3 * 17, 0, 255);
    if (clk > 16000u)
        clk = 16000u;
    st = acc ? 256 : 256 - sens * 3 / 4;                         /* SENSITIVITY: a soft hit sweeps less */
    v->syn = 1;
    v->sds = 1;
    v->wave = T7W_SINE;
    v->nmode = P->mode;
    v->fmr = P->skr;
    f16 = t7_hz16(P->tone, inst);
    v->binc = (uint32_t)(((uint64_t)f16 * 97392u) >> 16);
    ab = bend < 0 ? -bend : bend;
    v->bup = (uint8_t)(bend < 0);
    if (!ab) {
        v->sinc = 0;
    } else if (bend > 0) {                                       /* down: from binc * 2^(b/12) */
        uint64_t si = ((uint64_t)v->binc * (pow2_q16(ab * 16) - 65536u)) >> 16;
        v->sinc = (uint32_t)(si > 0x7FFFFFFFu ? 0x7FFFFFFFu : si);
    } else {                                                     /* up: from binc / 2^(b/12) */
        r = pow2_q16(-ab * 16);
        v->sinc = (uint32_t)(((uint64_t)v->binc * (65536u - r)) >> 16);
    }
    v->pe = 32767;
    v->pk = T7S_DK[clamp((int32_t)P->bsd - ds, 0, 31)];
    v->ae = 255 << 22;
    v->ak = T7S_DK[clamp((int32_t)P->dec - ds, 0, 31)];
    v->ac = v->ae >> 8;
    v->astep = 0;
    v->fe = 32767;
    v->fek = T7S_DK[clamp((int32_t)P->fsd - ds, 0, 31)];
    v->fp8 = fp << 8;
    v->fsw8 = fsw * st;
    v->kq = 131072 - res * 512;
    v->bal = bal;
    v->skin = skin;
    v->cinc0 = clk * 97392u;
    v->ce = clv << 14;
    v->cph = 0;
    v->ne = v->nc = v->nstep = v->ml = 0;
    v->imax = v->fmi = 0;
    v->burst = 0;
    v->bn = 1;
    v->ic1 = v->ic2 = 0;
    v->ph = v->mph = 0;
    if (!v->rnd)
        v->rnd = 0x2545F491u + inst;
    v->cc = 0;
    v->pos = v->fstart = v->end = 0;
}

static void t7_hit(uint32_t inst, int acc)
{
    uint32_t zi = (uint32_t)t7.src_kit[inst] * T7_INST + t7.src_snd[inst];   /* the key's sound */
    const smp_zone_t *z;
    t7_voice_t *v = &t7.v[T7_GROUP[inst]];
    int32_t g = (int32_t)t7.level[inst] * t7.mvol / 60 * (acc ? 546 : 375);   /* 60 60: ~1.0 accented, ~0.69 plain (Q15) */
    if (g > 65535)
        g = 65535;                                               /* (2x at most: the mix stays in 32 bits) */
    if (t7.src_kit[inst] >= TR7_NKIT) {                          /* a synth kit's sound */
        v->inst = (int8_t)inst;
        v->gain = g;
        v->lpa = t7_lpa30((uint32_t)t7.cut[inst] * t7.mcut * 30u / 10000u);
        v->lp = 0;
        v->rev = 0;
        if ((t7.src_kit[inst] - TR7_NKIT) % T7_NSYN == T7_SDS_KIT)   /* the SDS kit: an SDS-800 channel */
            t7_sds_hit(v, &T7_SDSV[t7.src_snd[inst] % T7_INST], inst, acc);
        else
            t7_syn_hit(v, &T7_SYN[(t7.src_kit[inst] - TR7_NKIT) % T7_NSYN][t7.src_snd[inst] % T7_INST], inst);
        t7_adsr_hit(v, inst);
        return;
    }
    z = &SMP_ZONES[TR7_Z0 + zi];
    v->syn = 0;
    v->zi = (uint8_t)zi;
    v->inst = (int8_t)inst;
    v->pos = 0;
    v->frac = 0;
    v->pred = 0;
    v->idx = 0;
    v->prev = v->cur = 0;
    v->inc = (uint32_t)(((uint64_t)z->rate * pow2_q16(t7_tun(inst) * 16)) >> 16);
    v->gain = g;
    v->end = z->n * ((uint32_t)(t7_dec(inst) > 60 ? 30 : t7_dec(inst) / 2) + 1u) / 31u;        /* DECAY: the length kept */
    if (v->end < 64u)
        v->end = 64u;
    v->fstart = t7_dec(inst) >= 60 ? v->end : v->end - v->end / 3u;   /* the last third fades */
    v->fk = v->end > v->fstart ? (1u << 24) / (v->end - v->fstart) : 0;
    v->lpa = t7_lpa30((uint32_t)t7.cut[inst] * t7.mcut * 30u / 10000u);
    v->lp = 0;
    v->rev = t7.vr < 0;
    v->blkn = -1;
    if (v->rev)
        v->pos = v->end;                                /* the record backwards: from the end kept (a fade-in) */
}

static inline void t7_nib(uint32_t code, int32_t *pred, int32_t *idx)
{
    int32_t step = IMA_STEP[*idx], vd = step >> 3;
    if (code & 4u)
        vd += step;
    if (code & 2u)
        vd += step >> 1;
    if (code & 1u)
        vd += step >> 2;
    *pred = clamp(*pred + ((code & 8u) ? -vd : vd), -32768, 32767);
    *idx = clamp(*idx + IMA_IDX[code & 7u], 0, 88);
}

static inline int32_t t7_adpcm(const smp_zone_t *z, t7_voice_t *v)
{
    uint32_t b = SMP_DATA[z->off + (v->pos >> 1)];
    t7_nib((v->pos & 1u) ? (b >> 4) : (b & 15u), &v->pred, &v->idx);
    v->pos++;
    return v->pred;
}

/* REVERSE: decode the 64-sample block holding v->pos from its stored decoder state (gen_samples.py TR7_SEEK) */
static void t7_block(const smp_zone_t *z, t7_voice_t *v, uint32_t g)
{
    uint32_t b = v->pos / TR7_SEEK_N, p = b * TR7_SEEK_N, k, st = TR7_SEEK[TR7_SEEK0[v->zi] + b];
    int32_t pred = (int16_t)(st & 0xFFFFu), idx = (int32_t)(st >> 16);
    for (k = 0; k < TR7_SEEK_N && p + k < z->n; k++) {
        uint32_t c = SMP_DATA[z->off + ((p + k) >> 1)];
        t7_nib(((p + k) & 1u) ? (c >> 4) : (c & 15u), &pred, &idx);
        t7_blk[g][k] = (int16_t)pred;
    }
    v->blkn = (int16_t)b;
}

/* backwards -> forwards: the decoder's state at v->pos (from its block's stored state) */
static void t7_resync(const smp_zone_t *z, t7_voice_t *v)
{
    uint32_t b = v->pos / TR7_SEEK_N, p = b * TR7_SEEK_N, st = TR7_SEEK[TR7_SEEK0[v->zi] + b];
    v->pred = (int16_t)(st & 0xFFFFu);
    v->idx = (int32_t)(st >> 16);
    for (; p < v->pos && p < z->n; p++) {
        uint32_t c = SMP_DATA[z->off + (p >> 1)];
        t7_nib((p & 1u) ? (c >> 4) : (c & 15u), &v->pred, &v->idx);
    }
}

/* OP5 / OP4 held: the record pushed on (up to 3x) / pulled back (through a stop, up to 3x backwards); let go: back
 * to speed. A block at a time (~0.5 s to full speed either way, ~0.15 s back) */
static void t7_vinyl(void)
{
    const uint8_t *vp = t7.fp[FX_VINYL], *tp = t7.fp[FX_TAPE];
    int32_t w = t7.want_vinyl, t, d;
    if (w > 0) {                                       /* VINYL TOP: 1x .. 3.8x, PUSH: how fast it gets there */
        t = 4096 + vp[0] * 384;
        d = 4 + vp[2] * 2;
    } else if (w < 0) {                                /* BACK: 0.25x .. 3x backwards */
        t = -(1024 + vp[1] * 384);
        d = 4 + vp[2] * 2;
    } else if (t7.want_tape) {                         /* TAPE: down to DEPTH (15: a stop) in TIME (0.1 .. 3.1 s) */
        t = 4096 * (30 - tp[2]) / 30;
        d = (4096 - t) * 10 / (1378 * (1 + tp[0]));
        if (d < 1)
            d = 1;
        t7.tape_was = 1;
    } else {                                           /* let go: back to speed (TAPE SPIN UP / VINYL RETURN) */
        t = 4096;
        d = 8 + (30 - (t7.tape_was ? tp[1] : vp[3])) * 6;
    }
    t7.vr += clamp(t - t7.vr, -d, d);
    if (t7.vr == 4096)
        t7.tape_was = 0;
}

static uint32_t t7_step_len(uint32_t step)
{
    uint32_t base = (uint32_t)FS * 15u / (uint32_t)t7.bpm;     /* a 16th */
    uint32_t sw = base * t7.shuffle / 18u;                     /* SHUFFLE 6: the even 16ths 1/3 late */
    return (step & 1u) ? base - sw : base + sw;
}

static void t7_play_step(void)
{
    uint32_t i, s = t7.step;
    const uint16_t *p = t7.steps[t7.pat];
    int acc = (p[T7_ACC] >> s) & 1u;
    for (i = 0; i < T7_INST; i++)
        if ((p[i] >> s) & 1u) {
            t7.gate_now = (uint8_t)t7_gate_get(t7.pat, i, s);   /* GATE: this step's (0: one step) */
            t7_hit(i, acc);
        }
    t7.gate_now = 0;
    t7.tick++;
}

/* the delay TIME choices (KNOB 2 on the FX page): N_DTIME ids */
static const uint8_t T7_DTIME[6] = {2, 1, 12, 0, 11, 6};
static const char *const T7_DTIME_NAME[6] = {"1/16", "1/8", "1/8D", "1/4", "1/4D", "1/2"};

/* the effects and their 4 knobs on the FX page (name, top value, default, how it shows: 0 a number, 1 a delay
 * time, 2 the stutter rates, 3 ROOM / HALL, 4 OFF / ON) */
typedef struct { const char *name; uint8_t max, def, kind; } t7_fxp_t;
static const char *const T7_FX_NAME[FX_N] = {"STUT", "VINYL", "TAPE", "CRSH", "VERB", "SOLO", "DLY"};
static const t7_fxp_t T7_FXP[FX_N][4] = {
    {{"MIX", 30, 30, 0}, {"RATES", 2, 0, 2}, {"FILTER", 30, 14, 0}, {"QUANT", 1, 1, 4}},
    {{"TOP", 30, 20, 0}, {"BACK", 30, 20, 0}, {"PUSH", 30, 10, 0}, {"RETURN", 30, 14, 0}},
    {{"TIME", 30, 12, 0}, {"SPIN UP", 30, 12, 0}, {"DEPTH", 30, 30, 0}, {"DARK", 30, 16, 0}},
    {{"BITS", 30, 16, 0}, {"RATE", 30, 8, 0}, {"MIX", 30, 30, 0}, {"DRIVE", 30, 8, 0}},
    {{"AMOUNT", 30, 16, 0}, {"SIZE", 30, 24, 0}, {"DAMP", 30, 14, 0}, {"TYPE", 1, 0, 3}},
    {{"OTHERS", 30, 0, 0}, {"BOOST", 30, 0, 0}, {"OTH LPF", 30, 30, 0}, {"OTH ECHO", 30, 0, 0}},
    {{"TIME", 5, 2, 1}, {"FDBK", 30, 12, 0}, {"MIX", 30, 16, 0}, {"COLOR", 30, 18, 0}}};
static const char *const T7_RATES_NAME[3] = {"4 8 16", "8 16 32", "TRIP"};
static const uint8_t T7_RATES_DEN[3][3] = {{1, 2, 4}, {2, 4, 8}, {3, 6, 12}};   /* perform.c PF_DEN: beat / n */

/* ISR: the stutter and tape stop keys into perform.c (a stutter change waits for the 727's next 16th) */
static void t7_fx_apply(int on16)
{
    uint8_t w = t7.want_stut;
    if (w != t7.stut && (w == PF_N || on16 || !t7.playing || !t7.fp[FX_STUT][3])) {   /* QUANT: on the 16th */
        if (t7.stut != PF_N)
            perf_press(t7.stut, 0);
        if (w != PF_N)
            perf_press(w, 1);
        t7.stut = w;
    }
}

/* the 727 into Hortator's master (fx.c mix_block, before its buses): ml / mr the dry mix, sd / sr the delay and
 * reverb sends, n samples (Q15) */
static void t7_mix(int32_t *ml, int32_t *mr, int32_t *sd, int32_t *sr, uint32_t n)
{
    uint32_t f, g;
    int on16 = 0;
    int32_t ds = t7.dly_on ? (int32_t)t7.fp[FX_DLY][2] * 1092 : 0;
    int32_t rs = t7.verb_on ? (int32_t)t7.fp[FX_VERB][0] * 1092 : 0;
    int solo = t7.solo && t7.sel < T7_INST;
    const uint8_t *sp = t7.fp[FX_SOLO], *cp = t7.fp[FX_CRUSH];
    int32_t dark = t7.tape_was ? t7.fp[FX_TAPE][3] : 0;
    if (!t7.on || !t7.ready)
        return;
    if (t7.audition >= 0) {
        t7.gate_now = t7.gating ? 255u : 0u;           /* GATE: a live hit holds until its key comes up */
        t7_hit((uint32_t)t7.audition, 0);
        t7.gate_now = 0;
        t7.audition = -1;
    }
    uint32_t av, back;
    t7_vinyl();
    av = (uint32_t)(t7.vr < 0 ? -t7.vr : t7.vr);
    back = t7.vr < 0;
    for (g = 0; g < T7_NGRP; g++) {                    /* the record turned round: each voice too */
        t7_voice_t *v = &t7.v[g];
        if (v->inst >= 0 && !v->syn && v->rev != back) {
            v->rev = (uint8_t)back;
            v->blkn = -1;
            if (!back)
                t7_resync(&SMP_ZONES[TR7_Z0 + (uint32_t)v->zi], v);
        }
    }
    for (f = 0; f < n; f++) {
        int32_t sum = 0, so = 0;                       /* (so: SOLO's others) */
        if (t7.playing) {
            if (t7.kick) {                             /* PLAY: step 1 at once */
                t7.kick = 0;
                t7.spos = 0;
                t7.step = 0;
                t7_play_step();
                on16 = 1;
            }
            t7.spos += av;                             /* Q12 samples: the record's speed */
            if (t7.spos >= t7_step_len(t7.step) << 12) {
                t7.spos -= t7_step_len(t7.step) << 12;
                if (t7.spos >= t7_step_len(t7.step) << 12)
                    t7.spos = 0;
                if (back) {
                    t7.step = (uint8_t)((t7.step + 15u) & 15u);   /* backwards through the pattern */
                } else {
                    t7.step = (uint8_t)((t7.step + 1u) & 15u);
                    if (!t7.step && t7.next_pat != t7.pat)
                        t7.pat = t7.next_pat;          /* a new pattern starts on the bar */
                }
                t7_play_step();
                on16 = 1;
            }
        }
        for (g = 0; g < T7_NGRP; g++) {
            t7_voice_t *v = &t7.v[g];
            const smp_zone_t *z;
            int32_t s;
            if (v->inst < 0)
                continue;
            if (v->syn) {                              /* a synth sound */
                s = v->sds ? t7_sds(v, av) : t7_syn(v, av);
                if (v->inst < 0)
                    continue;
                if (v->eon) {                          /* ADSR */
                    s = (int32_t)(((int64_t)s * (v->ec >> 14)) >> 16);
                    v->ec += v->est;
                }
                goto t7_voice_out;
            }
            z = &SMP_ZONES[TR7_Z0 + (uint32_t)v->zi];
            v->frac += (uint32_t)(((uint64_t)v->inc * av) >> 12);   /* the record's speed */
            while (v->frac >= 65536u) {
                v->frac -= 65536u;
                v->prev = v->cur;
                if (v->rev) {                          /* the record backwards: a block at a time */
                    if (!v->pos) {
                        v->inst = -1;
                        break;
                    }
                    v->pos--;
                    if ((int32_t)(v->pos / TR7_SEEK_N) != v->blkn)
                        t7_block(z, v, g);
                    v->cur = t7_blk[g][v->pos % TR7_SEEK_N];
                } else {
                    if (v->pos >= v->end) {
                        v->inst = -1;
                        break;
                    }
                    v->cur = t7_adpcm(z, v);
                }
            }
            if (v->inst < 0)
                continue;
            s = v->prev + (int32_t)(((int64_t)(v->cur - v->prev) * (int32_t)(v->frac >> 1)) >> 15);
        t7_voice_out:
            if (v->lpa < 32767) {                      /* FILTER */
                v->lp += ((s - v->lp) * v->lpa) >> 15;
                s = v->lp;
            }
            if (v->pos > v->fstart && v->pos <= v->end)   /* DECAY's fade (backwards: its fade-in) */
                s = (int32_t)(((int64_t)s * (int32_t)(((v->end - v->pos) * v->fk) >> 9)) >> 15);
            if (solo && v->inst != (int8_t)t7.sel)    /* MONO: the others apart */
                so += (s * v->gain) >> 15;
            else
                sum += (s * v->gain) >> 15;
        }
        sum >>= 1;                                     /* headroom: 9 voices (MASTER, the limiter: fx.c) */
        if (solo) {                                    /* SOLO: BOOST, the others' OTHERS level, LPF, ECHO */
            so >>= 1;
            sum += sum * sp[1] / 30;
            if (sp[2] < 30u) {
                t7.olp += ((so - t7.olp) * t7_lpa30(sp[2])) >> 15;
                so = t7.olp;
            }
            if (sp[3])
                sd[f] += (so * (int32_t)sp[3] * 1092) >> 15;
            sum += so * (int32_t)sp[0] / 30;
        }
        if (t7.crush_on) {                             /* PIT: CRUSH: DRIVE, RATE (sample hold), BITS, MIX */
            int32_t x = clamp((sum * (4096 + (int32_t)cp[3] * 512)) >> 12, -32767, 32767);
            uint32_t sh = (uint32_t)cp[0] * 13u / 30u;    /* 0 .. 13 bits dropped */
            if (++t7.ccnt >= 1u + (uint32_t)cp[1]) {
                t7.ccnt = 0;
                t7.chold = (x >> sh) << sh;
            }
            sum += (t7.chold - sum) * (int32_t)cp[2] / 30;
        }
        if (dark) {                                    /* TAPE DARK: darker as it slows */
            int32_t sl = av < 4096u ? (int32_t)(4096u - av) : 0;
            t7.tlp += ((sum - t7.tlp) * T7_LPA[15 - dark * sl / 8192]) >> 15;
            sum = t7.tlp;
        } else {
            t7.tlp = sum;
        }
        ml[f] += sum;
        mr[f] += sum;
        if (ds)
            sd[f] += (sum * ds) >> 15;                 /* POLY: the delay */
        if (rs)
            sr[f] += (sum * rs) >> 15;                 /* GLO: the reverb */
    }
    t7_fx_apply(on16);
}

/* main: the song globals Hortator's FX read (tempo, delay, reverb) and the crush */
static void t7_fx_globals(void)
{
    song.g[G_BPM] = (int16_t)clamp(t7.bpm, 40, 240);
    song.g[G_CLOCK] = 0;
    song.g[G_DMODE] = 0;
    {
        const uint8_t *d = t7.fp[FX_DLY], *r = t7.fp[FX_VERB], *st = t7.fp[FX_STUT];
        uint32_t k;
        song.g[G_RTYPE] = r[3] ? 2 : 0;                /* ROOM / HALL */
        song.g[G_RSIZE] = (int16_t)(r[1] * 4 + 7);
        song.g[G_RDAMP] = (int16_t)(r[2] * 4);
        song.g[G_DTIME] = T7_DTIME[d[0] % 6u];
        song.g[G_DFDBK] = (int16_t)(d[1] * 7 / 2);
        song.g[G_DCOLOR] = (int16_t)(d[3] * 4 + 7);
        song.g[G_DMIX] = 110;
        for (k = 0; k < 3u; k++)                       /* STUT RATES */
            PF_DEN[k] = T7_RATES_DEN[st[1] % 3u][k];
        perf_k[3] = (int8_t)((30 - st[0]) * 100 / 30); /* STUT MIX (perform.c DEPTH: its cut) */
        perf_k[0] = (int8_t)(t7.want_stut != PF_N ? clamp(((int32_t)st[2] - 14) * 100 / 16, -100, 100) : 0);
        perf_k[1] = 0;                                 /* (the crush is the 727's own now) */
        perf_k[2] = 0;
    }
}

/* ------------------------------------------------------------------ input --- */

static int t7_held(uint32_t label) { return (fm1_in.buttons >> panel.btn[label]) & 1u; }
static int t7_edit_held(void) { return t7.editon; }   /* EDIT latched: key = the voice, KNOB 1..4 = its own */

static void t7_pat_name(char *b, uint32_t pat)      /* "A1" .. "A64": the bank's letter */
{
    b[0] = (char)('A' + t7.bank);
    fmt_int(b + 1, (int32_t)(pat % T7_NPAT) + 1);
}

static void t7_start_stop(void)
{
    if (t7.playing) {
        t7.playing = 0;
        if (t7.save_due)
            t7_save();
    } else {
        t7.kick = 1;                                   /* the ISR plays step 1 at once */
        t7.pat = t7.next_pat;
        t7.playing = 1;
    }
    t7.dirty = 1;
}

/* the black keys (note index): OP1 OP2 OP3 OP4 OP5 OP6 PIT GLO MONO POLY */
enum { T7K_OP1 = 1, T7K_OP2 = 3, T7K_OP3 = 5, T7K_OP4 = 8, T7K_OP5 = 10, T7K_OP6 = 13, T7K_PIT = 15, T7K_GLO = 17,
       T7K_MONO = 20, T7K_POLY = 22, T7K_PICK = 25 };
static const uint8_t T7_STUT_KEY[3] = {T7K_OP1, T7K_OP2, T7K_OP3};
static const uint8_t T7_STUT_PF[3] = {PF_R8, PF_R16, PF_R32};   /* perform.c PF_DEN: 1/4 1/8 1/16 */

static void t7_black(uint32_t notes)
{
    static uint32_t ord;
    uint32_t held = fm1_in.notes, k, best = 0;
    uint8_t w = PF_N;
    for (k = 0; k < 3u; k++) {                         /* OP1..3 held: stutter, the last pressed */
        if ((notes >> T7_STUT_KEY[k]) & 1u)
            t7.stut_ord[k] = ++ord;
        if (((held >> T7_STUT_KEY[k]) & 1u) && t7.stut_ord[k] >= best) {
            best = t7.stut_ord[k];
            w = T7_STUT_PF[k];
        }
    }
    if (w != t7.want_stut) {
        t7.want_stut = w;
        t7.dirty = 1;
    }
    {                                                  /* an effect key touched: the FX page's knobs are its */
        static const uint8_t KF[][2] = {{T7K_OP1, FX_STUT}, {T7K_OP2, FX_STUT}, {T7K_OP3, FX_STUT},
                                        {T7K_OP4, FX_VINYL}, {T7K_OP5, FX_VINYL}, {T7K_OP6, FX_TAPE},
                                        {T7K_PIT, FX_CRUSH}, {T7K_GLO, FX_VERB}, {T7K_MONO, FX_SOLO},
                                        {T7K_POLY, FX_DLY}};
        for (k = 0; k < sizeof KF / sizeof KF[0]; k++)
            if ((notes >> KF[k][0]) & 1u) {
                t7.ffocus = KF[k][1];
                t7.dirty = 1;
            }
    }
    if ((uint8_t)((held >> T7K_OP6) & 1u) != t7.want_tape) {   /* OP6 held: tape stop */
        t7.want_tape = (uint8_t)((held >> T7K_OP6) & 1u);
        t7.dirty = 1;
    }
    {                                                  /* OP5 / OP4 held: the record on / back (OP5 wins) */
        int8_t w = (int8_t)(((held >> T7K_OP5) & 1u) ? 1 : ((held >> T7K_OP4) & 1u) ? -1 : 0);
        if (w != t7.want_vinyl) {
            t7.want_vinyl = w;
            t7.dirty = 1;
        }
    }
    t7.picking = 0;                                    /* (the top black key: GATE now, t7_input) */
    if ((notes >> T7K_PIT) & 1u) {
        t7.crush_on = !t7.crush_on;
        t7_say(t7.crush_on ? "CRUSH ON" : "CRUSH OFF");
    }
    if ((notes >> T7K_GLO) & 1u) {
        t7.verb_on = !t7.verb_on;
        t7_say(t7.verb_on ? "REVERB ON" : "REVERB OFF");
    }
    if ((notes >> T7K_MONO) & 1u) {
        t7.solo = !t7.solo;
        t7_say(t7.solo ? "SOLO ON" : "SOLO OFF");
    }
    if ((notes >> T7K_POLY) & 1u) {
        t7.dly_on = !t7.dly_on;
        t7_say(t7.dly_on ? "DELAY ON" : "DELAY OFF");
    }
}

/* the panel, every main-loop pass: 1 = the 727 took it (Hortator's ui_input returns) */
static int t7_input(uint32_t pressed, uint32_t notes, uint32_t now)
{
    uint32_t k;
    int32_t s;
    if (!t7.on)
        return 0;
    if (!t7.ready)
        t7_init();
    if ((fm1_in.notes >> T7K_PICK) & 1u) {             /* the top black key held: GATE, the sequencer on screen */
        uint32_t held = fm1_in.notes, sm = 15000u / (uint32_t)clamp(t7.bpm, 40, 240);   /* a step, ms */
        if (!t7.gating) {
            t7.gating = 1;
            t7.dirty = 1;
        }
        for (k = 0; k < 16u; k++) {
            if ((notes >> STEP_KEY[k]) & 1u) {         /* down: the step on, the sound held */
                t7_gk_t0[k] = fm1_ms | 1u;
                if (t7.sel < T7_NTRK)
                    t7.steps[t7.next_pat][t7.sel] |= (uint16_t)(1u << k);
                if (t7.sel < T7_INST)
                    t7.audition = (int8_t)t7.sel;
                t7.dirty = 1;
            } else if (t7_gk_t0[k] && !((held >> STEP_KEY[k]) & 1u)) {   /* up: its gate, quarter steps */
                uint32_t q = ((fm1_ms - t7_gk_t0[k]) * 4u + sm / 2u) / sm;
                t7_gk_t0[k] = 0;
                if (t7.sel < T7_INST) {
                    t7_voice_t *v = &t7.v[T7_GROUP[t7.sel]];
                    t7_gate_set(t7.next_pat, t7.sel, k, q < 1u ? 1u : q > 15u ? 15u : q);
                    if (v->inst == (int8_t)t7.sel && v->egate > 1u)
                        v->egate = 1;                  /* the held sound: released */
                }
                t7.dirty = 1;
            }
        }
        enc_take(panel.enc[EN_ALGO]);                  /* everything else: ignored while held */
        enc_take(panel.enc[EN_PRESET]);
        enc_take(panel.enc[EN_SELECT]);
        enc_take(panel.enc[EN_K1]);
        enc_take(panel.enc[EN_K2]);
        enc_take(panel.enc[EN_K3]);
        enc_take(panel.enc[EN_K4]);
        return 1;
    }
    if (t7.gating) {                                   /* GATE let go: keys still down end now */
        for (k = 0; k < 16u; k++)
            if (t7_gk_t0[k]) {
                uint32_t sm = 15000u / (uint32_t)clamp(t7.bpm, 40, 240), q = ((fm1_ms - t7_gk_t0[k]) * 4u + sm / 2u) / sm;
                if (t7.sel < T7_INST)
                    t7_gate_set(t7.next_pat, t7.sel, k, q < 1u ? 1u : q > 15u ? 15u : q);
                t7_gk_t0[k] = 0;
            }
        t7.gating = 0;
        t7.dirty = 1;
    }
    if (t7.editon && t7.sel < T7_INST) {               /* EDIT on: ALGORITHM the voice's sound, PRESETS its kit */
        int32_t da = panel_enc(EN_ALGO), dp = panel_enc(EN_PRESET);
        uint32_t i = t7.sel;
        if (da)
            t7.src_snd[i] = (uint8_t)(((int32_t)t7.src_snd[i] + da % 15 + 15) % 15);
        if (dp)
            t7.src_kit[i] = (uint8_t)(((int32_t)t7.src_kit[i] + dp % (int32_t)T7_NKITS + (int32_t)T7_NKITS) % (int32_t)T7_NKITS);
        if (da | dp) {
            t7.audition = (int8_t)i;
            t7.dirty = 1;
        }
    }
    if ((pressed >> panel.btn[B_PLAY]) & 1u)
        t7_start_stop();
    if ((pressed >> panel.btn[B_SAVE]) & 1u && t7.kitpage) {   /* the kit screen: SAVE, then key 5..8 */
        t7.storing = !t7.storing;
        t7_say(t7.storing ? "SAVE TO KEY 5-8" : "NOT SAVED");
    } else if ((pressed >> panel.btn[B_SAVE]) & 1u) {
        if (t7_held(B_SCL)) {                          /* SEL + SAVE: the factory patterns back (SAVE keeps them) */
            t7_factory();
            t7_say("FACTORY BANK");
        } else {
            t7_save();
        }
    }
    if ((pressed >> panel.btn[B_OCTUP]) & 1u || (pressed >> panel.btn[B_OCTDN]) & 1u) {
        char m[16] = "PATTERN ";
        int up = (pressed >> panel.btn[B_OCTUP]) & 1u;
        if (t7_held(B_SCL)) {                          /* SEL held: the bank */
            t7_set_bank(t7.bank + (up ? 1u : T7_NBANK - 1u));
        } else {
            t7.next_pat = (uint8_t)((t7.next_pat + (up ? 1u : T7_NPAT - 1u)) % T7_NPAT);
            if (!t7.playing)
                t7.pat = t7.next_pat;
            t7_pat_name(m + 8, t7.next_pat);
            t7_say(m);
        }
    }
    if (t7_held(B_REC)) {                              /* REC held 1 s: clear the line */
        if (!t7.rec_t0)
            t7.rec_t0 = now | 1u;
        else if (t7.rec_t0 != 2u && now - t7.rec_t0 > 1000u * 1000u * FM1_TICKS_PER_US) {
            t7.steps[t7.next_pat][t7.sel] = 0;
            t7.rec_t0 = 2u;
            t7_say("LINE CLEARED");
        }
    } else {
        t7.rec_t0 = 0;
    }
    for (k = 0; k < 16u; k++) {
        if (!((notes >> STEP_KEY[k]) & 1u))
            continue;
        if (t7.kitpage && t7.storing) {         /* SAVE pressed: key 5..8 stores, another key cancels */
            t7.storing = 0;
            if (k >= T7_NKITS && k < T7_NLIST)
                t7_store_kit(k - T7_NKITS);
            else
                t7_say("NOT SAVED");
        } else if (t7.kitpage || (t7_held(B_SCL) && !t7_edit_held())) {   /* the kit list / SEL + key: kit n */
            if (k < T7_NLIST) {
                t7_set_kit(k);
                if (t7.sel < T7_INST)
                    t7.audition = (int8_t)t7.sel;
            }
        } else if (t7_edit_held()) {                   /* EDIT + key: the voice to edit */
            t7.sel = (uint8_t)k;
            if (k < T7_INST)
                t7.audition = (int8_t)k;
        } else {                                       /* key: its step */
            t7.steps[t7.next_pat][t7.sel] ^= (uint16_t)(1u << k);
        }
        t7.dirty = 1;
    }
    s = panel_enc(EN_ALGO);
    if (s && t7.kitpage) {                             /* the kit screen: ALGORITHM picks the kit */
        t7_kit_step(s);
        if (t7.sel < T7_INST)
            t7.audition = (int8_t)t7.sel;
        t7.dirty = 1;
    } else if (s) {
        t7.bpm = (int16_t)clamp(t7.bpm + s, 40, 240);
        t7.dirty = 1;
    }
    s = panel_enc(EN_SELECT);
    if (s && t7_held(B_SCL) && !t7_edit_held()) {     /* SEL held: SELECT picks the kit */
        t7_kit_step(s);
        if (!t7.playing && t7.sel < T7_INST)
            t7.audition = (int8_t)t7.sel;
        t7.dirty = 1;
    } else if (s && t7.fxpage) {                       /* the FX page: SELECT picks the effect */
        t7.ffocus = (uint8_t)clamp((int32_t)t7.ffocus + s, 0, FX_N - 1);
        t7.dirty = 1;
    } else if (s) {
        t7.sel = (uint8_t)clamp((int32_t)t7.sel + s, 0, (int32_t)T7_NTRK - 1);
        t7.dirty = 1;
    }
    if ((pressed >> panel.btn[B_FX]) & 1u) {           /* FX: the knobs are the effects' / the voice's */
        t7.fxpage = !t7.fxpage;
        t7.kitpage = t7.synpage = 0;
        t7.dirty = 1;
    }
    if ((pressed >> panel.btn[B_LFO]) & 1u) {          /* LFO: the kit list */
        t7.kitpage = !t7.kitpage;
        t7.fxpage = t7.synpage = t7.storing = 0;
        t7.dirty = 1;
    }
    if ((pressed >> panel.btn[B_EDIT]) & 1u) {         /* EDIT: on / off */
        t7.editon = !t7.editon;
        t7.dirty = 1;
    }
    if ((pressed >> panel.btn[B_ENV]) & 1u) {          /* ENV: the synth knobs of the selected sound (SDS: 2 pages) */
        t7.synpage = (uint8_t)(t7.synpage == 0u ? 1u : t7.synpage == 1u && t7_is_sds(t7.sel) ? 2u : t7.synpage < 3u ? 3u : 0u);   /* 3: ADSR */
        t7.fxpage = t7.kitpage = 0;
        t7.dirty = 1;
    }
    t7_black(notes);
    if (t7.kitpage) {                                  /* KNOB 1: the kit */
        int32_t d1 = panel_enc(EN_K1);
        enc_take(panel.enc[EN_K2]);
        enc_take(panel.enc[EN_K3]);
        enc_take(panel.enc[EN_K4]);
        if (d1) {
            t7_kit_step(d1);
            if (t7.sel < T7_INST)
                t7.audition = (int8_t)t7.sel;
            t7.dirty = 1;
        }
    } else if (t7.fxpage) {                            /* KNOB 1..4: CRUSH, DELAY TIME, FEEDBACK, REVERB */
        int32_t d[4], j;                               /* the focused effect's 4 knobs */
        d[0] = panel_enc(EN_K1);
        d[1] = panel_enc(EN_K2);
        d[2] = panel_enc(EN_K3);
        d[3] = panel_enc(EN_K4);
        for (j = 0; j < 4; j++)
            if (d[j]) {
                uint8_t *v = &t7.fp[t7.ffocus][j];
                *v = (uint8_t)clamp((int32_t)*v + d[j], 0, T7_FXP[t7.ffocus][j].max);
                t7.dirty = 1;
            }
    } else if (t7.synpage && t7.sel < T7_INST) {       /* KNOB 1..4: SNAP SWEEP FM COLOR */
        int32_t d[4], j;
        d[0] = panel_enc(EN_K1);
        d[1] = panel_enc(EN_K2);
        d[2] = panel_enc(EN_K3);
        d[3] = panel_enc(EN_K4);
        for (j = 0; j < 4; j++)
            if (d[j]) {
                uint8_t *kv = t7.synpage == 3u ? &t7.adsr[t7.sel][j] : t7.synpage == 2u ? &t7.syn2[t7.sel][j] : &t7.syn[t7.sel][j];
                if (t7.synpage == 2u && j == 3)
                    continue;                          /* (page 2: three controls) */
                *kv = (uint8_t)clamp((int32_t)*kv + d[j], 0, 30);
                t7.dirty = 1;
                if (!t7.playing)                       /* stopped: hear the selected sound (playing: the next hit) */
                    t7.audition = (int8_t)t7.sel;
            }
    } else if (!t7_edit_held()) {                      /* KNOB 1..4: the whole mix's VOL PIT DEC CUT */
        int32_t d[4], j;
        d[0] = panel_enc(EN_K1);
        d[1] = panel_enc(EN_K2);
        d[2] = panel_enc(EN_K3);
        d[3] = panel_enc(EN_K4);
        for (j = 0; j < 4; j++)
            if (d[j]) {
                if (j == 0)
                    t7.mvol = (uint8_t)clamp((int32_t)t7.mvol + d[j], 1, 100);
                else if (j == 1)
                    t7.mpit = (int8_t)clamp((int32_t)t7.mpit + d[j], -50, 50);
                else if (j == 2)
                    t7.mdec = (uint8_t)clamp((int32_t)t7.mdec + d[j], 1, 100);
                else
                    t7.mcut = (uint8_t)clamp((int32_t)t7.mcut + d[j], 1, 100);
                t7.dirty = 1;
                if (!t7.playing && t7.sel < T7_INST)
                    t7.audition = (int8_t)t7.sel;
            }
    } else if (t7.sel < T7_INST) {                     /* EDIT held: the edited voice's */
        s = panel_enc(EN_K1);
        if (s) {
            t7.level[t7.sel] = (uint8_t)clamp(t7.level[t7.sel] + s, 1, 100);
            t7.dirty = 1;
            if (!t7.playing)
                t7.audition = (int8_t)t7.sel;
        }
        s = panel_enc(EN_K2);
        if (s) {
            t7.tune[t7.sel] = (int8_t)clamp(t7.tune[t7.sel] + s, -50, 50);
            t7.dirty = 1;
            if (!t7.playing)                       /* stopped only: the selected sound */
                t7.audition = (int8_t)t7.sel;
        }
        s = panel_enc(EN_K3);
        if (s) {
            t7.decay[t7.sel] = (uint8_t)clamp(t7.decay[t7.sel] + s, 1, 100);
            t7.dirty = 1;
            if (!t7.playing)                       /* stopped only: the selected sound */
                t7.audition = (int8_t)t7.sel;
        }
        s = panel_enc(EN_K4);
        if (s) {
            t7.cut[t7.sel] = (uint8_t)clamp(t7.cut[t7.sel] + s, 1, 100);
            t7.dirty = 1;
            if (!t7.playing)                       /* stopped only: the selected sound */
                t7.audition = (int8_t)t7.sel;
        }
    } else {
        enc_take(panel.enc[EN_K1]);
        enc_take(panel.enc[EN_K2]);
        enc_take(panel.enc[EN_K3]);
        enc_take(panel.enc[EN_K4]);
    }
    s = panel_enc(EN_PRESET);
    if (s && t7_held(B_SCL)) {                         /* SEL + PRESETS: shuffle */
        t7.shuffle = (uint8_t)clamp(t7.shuffle + s, 0, 6);
        t7.dirty = 1;
    } else if (s) {                                    /* PRESETS: the pattern (playing: from the next bar) */
        t7.next_pat = (uint8_t)(((int32_t)t7.next_pat + s % (int32_t)T7_NPAT + (int32_t)T7_NPAT) % (int32_t)T7_NPAT);
        if (!t7.playing)
            t7.pat = t7.next_pat;
        t7.dirty = 1;
    }
    t7_fx_globals();
    return 1;
}

/* ------------------------------------------------------------------ LEDs --- */

/* the LEDs out: lit ones full; the 12 buttons top right (FX .. REC) unlit: 10 % (led_dim.c's mid layer, lit in 2
 * frames of 20: no CPU, unlike the glow), the rest dark */
static void t7_leds_out(const uint8_t *nl)
{
    uint32_t lay[FM1_NCOL] = {0}, b, c;
    for (b = 0; b < 41u; b++) {
        uint8_t q = led_pos[b];
        uint32_t bit;
        if (q == 0xFF)
            continue;
        bit = 1u << (q & 7u);
        if (nl[q >> 3] & bit)
            lay[q >> 3] |= bit;                        /* lit: full */
    }
    for (b = B_FX; b <= B_REC; b++) {                  /* the top right group: the unlit ones glow */
        uint8_t q = panel.btn[b] < 41u ? led_pos[panel.btn[b]] : 0xFF;
        uint32_t bit;
        if (q == 0xFF)
            continue;
        bit = 1u << (q & 7u);
        if (!(nl[q >> 3] & bit))
            lay[q >> 3] |= bit << 8;
    }
    led_mid_ph = 1u | 1u << 10;                        /* frames 0 and 10 of 20: 10 % */
    led_glow_w = 0;
    led_br_on = 0;
    for (c = 0; c < FM1_NCOL; c++)
        led_lay[c] = lay[c];                           /* one store per column (led_dim.c) */
    led_dim_on = 1;
}

static int t7_leds(void)
{
    uint8_t nl[FM1_NCOL] = {0}, nb[FM1_NCOL] = {0};
    uint32_t k, line = t7.steps[t7.next_pat][t7.sel];
    if (!t7.on)
        return 0;
    led_put(nl, panel.btn[B_PLAY], t7.playing && !(t7.step & 3u));   /* the beat: steps 1 5 9 13 */
    led_put(nl, panel.btn[B_SCL], t7_held(B_SCL));
    led_put(nl, panel.btn[B_EDIT], t7.editon);
    for (k = 0; k < 16u; k++) {
        int on;
        if (t7.kitpage && t7.storing)
            on = k >= T7_NKITS && k < T7_NLIST;        /* SAVE: where it can go */
        else if (t7.kitpage || (t7_held(B_SCL) && !t7_edit_held() && !t7.picking))
            on = k == t7.kit;                          /* the kit picked */
        else if (t7_edit_held() || t7.picking)
            on = k == t7.sel;                          /* the instrument picked */
        else
            on = ((line >> k) & 1u) != (t7.playing && k == t7.step);   /* the line, the playing step inverted */
        led_put(nl, 14u + STEP_KEY[k], on);
    }
    led_put(nl, panel.btn[B_FX], t7.fxpage);
    led_put(nl, panel.btn[B_LFO], t7.kitpage);
    led_put(nl, panel.btn[B_ENV], t7.synpage);
    led_put(nl, 14u + T7K_OP1, t7.want_stut == PF_R8);   /* the black keys: what is on */
    led_put(nl, 14u + T7K_OP2, t7.want_stut == PF_R16);
    led_put(nl, 14u + T7K_OP3, t7.want_stut == PF_R32);
    led_put(nl, 14u + T7K_OP4, t7.want_vinyl < 0);
    led_put(nl, 14u + T7K_OP5, t7.want_vinyl > 0);
    led_put(nl, 14u + T7K_PICK, t7.gating);
    led_put(nl, 14u + T7K_OP6, t7.want_tape);
    led_put(nl, 14u + T7K_PIT, t7.crush_on);
    led_put(nl, 14u + T7K_GLO, t7.verb_on);
    led_put(nl, 14u + T7K_MONO, t7.solo);
    led_put(nl, 14u + T7K_POLY, t7.dly_on);
    (void)nb;
    t7_leds_out(nl);
    return 1;
}

/* ------------------------------------------------------------------ screen --- */

#define T7_GX 64                       /* the grid's first column */
#define T7_GP 11                       /* column pitch */
#define T7_GY 16                       /* the first row's top */
#define T7_RP 13                       /* row pitch */
#define T7_INFO_Y 152

/* the Drummatic's text: MD_F3 at 1.5 x the scale asked (1: 1.5x, 2: 3x, 4: 6x) */
static int32_t t7_tx(int32_t x, int32_t y, uint32_t sc, const char *s, uint16_t c)
{
    return md_texth(x, y, &MD_F3, sc * 3u, s, c);
}
static int32_t t7_tw(uint32_t sc, const char *s)
{
    return md_texth_w(&MD_F3, sc * 3u, s);
}

static void t7_dot(int32_t cx, int32_t cy, int solid, uint16_t ink)
{
    if (solid) {
        cv_rect(cx - 1, cy - 3, 3, 7, ink);
        cv_rect(cx - 3, cy - 1, 7, 3, ink);
        cv_rect(cx - 2, cy - 2, 5, 5, ink);
    } else {
        cv_ring(cx, cy, 3, ink);
    }
}

static void t7_box(int32_t x, int32_t y, int32_t w, int32_t h, const char *title, uint16_t ink)
{
    cv_frame(x, y, w, h, ink);
    if (title)
        t7_tx(x + 3, y + 3, 1, title, ink);
}

/* RGB565: a towards b, a's share w / 15 */
static uint16_t t7_mix565(uint16_t a, uint16_t b, uint32_t w)
{
    uint32_t r = ((a >> 11) * w + (b >> 11) * (15u - w)) / 15u;
    uint32_t g = (((a >> 5) & 63u) * w + ((b >> 5) & 63u) * (15u - w)) / 15u;
    uint32_t bl = ((a & 31u) * w + (b & 31u) * (15u - w)) / 15u;
    return (uint16_t)(r << 11 | g << 5 | bl);
}

/* the key's sound (mix and match): its name and code in its own machine's layout */
static const char *t7_snd_name(uint32_t i)
{
    return i < T7_INST ? T7_NAME_L[t7_lay(t7.src_kit[i])][t7.src_snd[i]] : "ACCENT";
}
static const char *t7_snd_code(uint32_t i)
{
    return i < T7_INST ? T7_CODE_L[t7_lay(t7.src_kit[i])][t7.src_snd[i]] : "ACC";
}

/* a knob: 16 points on a 270-degree arc, lit up to v (0..15), its label above, value text below */
static const int8_t T7_ARC[16][2] = {{-9, 9}, {-12, 6}, {-13, 2}, {-13, -2}, {-12, -6}, {-9, -9}, {-6, -12},
                                     {-2, -13}, {2, -13}, {6, -12}, {9, -9}, {12, -6}, {13, -2}, {13, 2}, {12, 6},
                                     {9, 9}};
static void t7_knob(int32_t x, int32_t y, const char *label, uint32_t v, const char *val, uint16_t ink, uint16_t bg)
{
    int32_t cx = x + 28, cy = y + 28, sc = 3;
    while (sc > 1 && t7_tw(sc, val) > 54)
        sc--;
    uint32_t k;
    (void)bg;
    cv_frame(x, y, 56, 74, ink);
    t7_tx(cx - t7_tw(1, label) / 2, y + 4, 1, label, ink);
    cv_ring(cx, cy, 7, ink);
    for (k = 0; k < 16u; k++) {
        int32_t px = cx + T7_ARC[k][0], py = cy + T7_ARC[k][1];
        if (k <= v)
            cv_rect(px - 1, py - 1, 3, 3, ink);
        else
            cv_rect(px, py, 1, 1, ink);
    }
    cv_rect(cx + T7_ARC[v & 15u][0] / 2 - 1, cy + T7_ARC[v & 15u][1] / 2 - 1, 3, 3, ink);   /* the pointer */
    t7_tx(cx - t7_tw(sc, val) / 2, y + 50, sc, val, ink);   /* the value, big */
}

static void t7_chip(int32_t *x, int32_t y, const char *t, int on, uint16_t ink, uint16_t bg)
{
    int32_t w = t7_tw(1, t) + 5;
    if (on) {
        cv_rect(*x, y, w, 10, ink);
        t7_tx(*x + 3, y + 2, 1, t, bg);
    } else {
        cv_frame(*x, y, w, 10, ink);
        t7_tx(*x + 3, y + 2, 1, t, ink);
    }
    *x += w + 3;
}

static void t7_fx_scene(char *b, uint16_t ink, uint16_t bg)
{
    static const char *const OO[2] = {"OFF", "ON"}, *const RH[2] = {"ROOM", "HALL"};
    int32_t x = 2, y = T7_INFO_Y - 2, j;
    uint32_t e = t7.ffocus % FX_N;
    int on[FX_N];
    for (j = 0; j < 4; j++) {                          /* the focused effect's 4 knobs */
        const t7_fxp_t *q = &T7_FXP[e][j];
        uint32_t v = t7.fp[e][j];
        const char *val = b;
        if (q->kind == 1)
            val = T7_DTIME_NAME[v % 6u];
        else if (q->kind == 2)
            val = T7_RATES_NAME[v % 3u];
        else if (q->kind == 3)
            val = RH[v & 1u];
        else if (q->kind == 4)
            val = OO[v & 1u];
        else
            fmt_int(b, (int32_t)v);
        t7_knob(2 + j * 59, y, q->name, v * 15u / q->max, val, ink, bg);
    }
    y += 77;                                           /* the effects: filled = on, underlined = the knobs' */
    on[FX_STUT] = t7.want_stut != PF_N;
    on[FX_VINYL] = t7.want_vinyl != 0;
    on[FX_TAPE] = t7.want_tape;
    on[FX_CRUSH] = t7.crush_on;
    on[FX_VERB] = t7.verb_on;
    on[FX_SOLO] = t7.solo;
    on[FX_DLY] = t7.dly_on;
    for (j = 0; j < (int32_t)FX_N; j++) {
        int32_t x0 = x;
        t7_chip(&x, y, T7_FX_NAME[j], on[j], ink, bg);
        if ((uint32_t)j == e)
            cv_rect(x0, y + 11, x - x0 - 3, 2, ink);
    }
    if (t7.msg_t) {
        int32_t w = t7_tw(2, t7.msg) + 10;
        cv_rect(120 - w / 2, T7_INFO_Y + 48, w, 19, ink);
        t7_tx(120 - w / 2 + 5, T7_INFO_Y + 50, 2, t7.msg, bg);
    }
}

static void t7_scene(int sel_mode)
{
    uint16_t ink = T7_INK, bg = T7_BG, top = T7_TOP;
    const uint16_t *p = t7.steps[t7.next_pat];
    uint32_t r, i;
    char b[24];
    int play = t7.playing && t7.pat == t7.next_pat;
    cv_rect(0, 0, 240, 13, top);                      /* the STEP header strip: the kit colour */
    cv_frame(0, 0, 240, 14, ink);                     /* a dark outline (white shows on cream) */
    /* the step header */
    t7_tx(3, 3, 1, "STEP", ink);
    for (i = 0; i < 16u; i++) {                        /* 1 5 9 13 numbered (1.5x: no room for all 16), a tick */
        int32_t cx = T7_GX + (int32_t)i * T7_GP + T7_GP / 2;
        fmt_int(b, (int32_t)i + 1);
        if (play && i == t7.step) {
            cv_rect(cx - 6, 1, 13, 11, ink);
            t7_tx(cx - t7_tw(1, b) / 2, 3, 1, b, top);
        } else if (!(i & 3u)) {
            t7_tx(cx - t7_tw(1, b) / 2, 3, 1, b, ink);
        } else {
            cv_rect(cx, 5, 1, 3, ink);
        }
    }
    cv_rect(0, 13, 240, 1, ink);
    /* the rows */
    for (r = 0; r < T7_ROWS; r++) {
        int32_t cy = T7_GY + (int32_t)r * T7_RP + T7_RP / 2;
        int a = T7_ROW_A[r], bb = T7_ROW_B[r];
        int is_sel = t7.sel == a || t7.sel == bb;
        {                                              /* the name square: its sound's machine colour */
            uint16_t ca = a < (int)T7_INST ? T7_LAY_TAG(t7_lay(t7.src_kit[a])) : bg;
            int32_t w = T7_GX - 3, y0 = r ? cy - 6 : 14, h = cy - 6 + T7_RP - y0;   /* the first: up to the strip */
            if (bb >= 0 && t7.sel == bb)               /* the row's second sound edited: its pack's colour */
                ca = T7_LAY_TAG(t7_lay(t7.src_kit[bb]));
            cv_rect(0, y0, w, h, ca);                  /* the whole square: one pack's colour */
            if (is_sel) {                              /* the row edited: a thick frame */
                cv_frame(0, y0, w, h, ink);
                cv_frame(1, y0 + 1, w - 2, h - 2, ink);
            }
            {                                          /* the name's ink: the row's VOL (15 ink .. 0 gone) */
                uint32_t lv = a < (int)T7_INST ? t7.level[a] : 60u;
                if (bb >= 0 && t7.level[bb] > lv)
                    lv = t7.level[bb];
                t7_tx(3, cy - 3, 1, T7_ROW_NAME[r], t7_mix565(ink, ca, (lv > 60u ? 60u : lv) / 4u));
            }
        }
        cv_hdot(T7_GX, 239, cy, ink);
        for (i = 0; i < 16u; i++) {
            int32_t cx = T7_GX + (int32_t)i * T7_GP + T7_GP / 2;
            int ha = (p[a] >> i) & 1u, hb = bb >= 0 && ((p[bb] >> i) & 1u);
            if (ha || hb) {
                cv_rect(cx - 4, cy - 4, 9, 9, bg);
                if (ha && hb) {
                    t7_dot(cx, cy, 1, ink);
                    cv_ring(cx, cy, 5, ink);
                } else {
                    t7_dot(cx, cy, ha, ink);
                }
            } else {
                cv_rect(cx, cy - 1, 1, 3, ink);        /* a grid cross */
            }
        }
    }
    for (i = 0; i < 16u; i++) {                        /* the column lines (solid: the playing step) */
        int32_t cx = T7_GX + (int32_t)i * T7_GP + T7_GP / 2;
        if (play && i == t7.step)
            cv_rect(cx, T7_GY, 1, (int32_t)T7_ROWS * T7_RP, ink);
        else if (!(i & 3u))
            cv_vdot(cx, T7_GY, T7_GY + (int32_t)T7_ROWS * T7_RP, ink);
    }
    cv_rect(T7_GX - 2, 13, 1, T7_GY + (int32_t)T7_ROWS * T7_RP - 13, ink);
    cv_rect(0, T7_GY + (int32_t)T7_ROWS * T7_RP + 1, 240, 1, ink);

    if (sel_mode) {                                    /* EDIT / SEL / the top black key held: the 16 keys' sounds,
                                                        * each in its machine's colour */
        if (sel_mode == 2 && t7.sel < T7_INST) {       /* the picker: the key's sound, its kit */
            str_cpy(b, "KEY ", sizeof b);
            fmt_int(b + 4, (int32_t)t7.sel + 1);
            str_cpy(b + str_len(b), ": ", 4);
            t7_tx(4, T7_INFO_Y - 3, 1, b, ink);
            t7_tx(4 + t7_tw(1, b), T7_INFO_Y - 3, 1, t7_snd_name(t7.sel), ink);
            t7_tx(236 - t7_tw(1, "ALGO / PRESET"), T7_INFO_Y - 3, 1, "ALGO / PRESET", ink);
        } else {
            if (sel_mode == 3) {                       /* SEL: the kit (SELECT / key 1-8) */
                t7_tx(t7_tx(4, T7_INFO_Y - 3, 1, "KIT: ", ink), T7_INFO_Y - 3, 1, t7_kit_name(t7.kit), ink);
                t7_tx(236 - t7_tw(1, "SELECT / KEY 1-8"), T7_INFO_Y - 3, 1, "SELECT / KEY 1-8", ink);
            } else {
                t7_tx(4, T7_INFO_Y - 3, 1, sel_mode == 2 ? "PICK: HOLD + KEY" : t7_snd_name(t7.sel), ink);
                if (sel_mode == 1 && t7.sel < T7_INST) {   /* EDIT: the voice's knobs, KNOB 1..4 */
                    int32_t x;
                    str_cpy(b, "V", sizeof b);
                    fmt_int(b + 1, t7.level[t7.sel]);
                    str_cpy(b + str_len(b), " P", 4);
                    fmt_int(b + str_len(b), t7.tune[t7.sel]);
                    str_cpy(b + str_len(b), " D", 4);
                    fmt_int(b + str_len(b), t7.decay[t7.sel]);
                    str_cpy(b + str_len(b), " C", 4);
                    fmt_int(b + str_len(b), t7.cut[t7.sel]);
                    x = 236 - t7_tw(1, b);
                    t7_tx(x, T7_INFO_Y - 3, 1, b, ink);
                }
            }
        }
        for (i = 0; i < 16u; i++) {
            int32_t x = 2 + (int32_t)(i & 7u) * 30, y = T7_INFO_Y + 6 + (int32_t)(i >> 3) * 41;
            uint16_t c = i < T7_INST ? T7_LAY_TAG(t7_lay(t7.src_kit[i])) : bg;
            cv_rect(x, y, 27, 37, c);
            cv_frame(x, y, 27, 37, ink);
            if (i == t7.sel) {                         /* the one picked: a thick frame */
                cv_frame(x + 1, y + 1, 25, 35, ink);
                cv_frame(x + 2, y + 2, 23, 33, ink);
            }
            fmt_int(b, (int32_t)i + 1);
            t7_tx(x + 4, y + 4, 1, b, ink);
            t7_tx(x + 2, y + 18, t7_tw(2, t7_snd_code(i)) <= 24 ? 2 : 1, t7_snd_code(i), ink);
        }
        return;
    }
    if (t7.kitpage) {                                  /* LFO: the kits, key n / KNOB 1 */
        t7_tx(4, T7_INFO_Y, 1, t7.storing ? "SAVE TO: KEY 5-8" : "KIT: KEY 1-8   SAVE: STORE", ink);
        for (i = 0; i < T7_NLIST && i < 8u; i++) {     /* sound kits left, user kits right */
            int32_t x = 2 + (int32_t)(i / 4u) * 119, y = T7_INFO_Y + 10 + (int32_t)(i % 4u) * 19, w = 117;
            int used = i < T7_NKITS || t7.ukit[i - T7_NKITS].used;
            uint16_t c = used ? T7_LAY_TAG(t7_kit_lay(i)) : bg;
            fmt_int(b, (int32_t)i + 1);
            cv_rect(x, y, w, 17, c);
            cv_frame(x, y, w, 17, ink);
            if (i == t7.kit || (t7.storing && i >= T7_NKITS)) {   /* the one picked / where SAVE can go */
                cv_frame(x + 1, y + 1, w - 2, 15, ink);
                if (i == t7.kit)
                    t7_tx(x + w - 16, y + 1, 2, "<", ink);
            }
            t7_tx(x + 4, y + 5, 1, b, ink);
            t7_tx(x + 18, y + 5, 1, t7_kit_name(i), ink);
        }
        return;
    }
    if (t7.synpage) {                                  /* ENV: the synth knobs */
        static const char *const SN[4] = {"SNAP", "SWEEP", "FM", "COLOR"};
        static const char *const SD1[4] = {"FILTER", "SWEEP", "BEND", "BAL"};
        static const char *const SD3[3] = {"CLK P", "RESO", "SKIN"};
        const char *sd2[3] = {"", "CLICK", "SENS"};
        int32_t j, sd = t7.sel < T7_INST && t7_is_sds(t7.sel);
        if (t7.sel >= T7_INST) {
            t7_tx(4, T7_INFO_Y + 20, 2, "SYNTH: PICK A SOUND", ink);
            return;
        }
        if (t7.synpage == 2u && !sd)
            t7.synpage = 1;                            /* (another sound picked: one page) */
        if (t7.synpage == 3u) {                        /* ADSR: A D S R, 0..30 */
            static const char *const AD[4] = {"ATTACK", "DECAY", "SUSTAIN", "RELEASE"};
            for (j = 0; j < 4; j++) {
                uint32_t v = t7.adsr[t7.sel][j];
                if (j == 3 && v >= 30u)
                    str_cpy(b, "OFF", sizeof b);
                else
                    fmt_int(b, (int32_t)v);
                t7_knob(2 + j * 59, T7_INFO_Y - 2, AD[j], v / 2u, b, ink, bg);
            }
            str_cpy(b, "ADSR ", sizeof b);
            t7_tx(4, T7_INFO_Y + 77, 1, b, ink);
            t7_tx(4 + t7_tw(1, b), T7_INFO_Y + 77, 1, t7_snd_name(t7.sel), ink);
            return;
        }
        sd2[0] = SD3[T7_SDSV[t7.src_snd[t7.sel] % T7_INST].type % 3u];
        for (j = 0; j < (t7.synpage == 2u ? 3 : 4); j++) {
            uint32_t v = t7.synpage == 2u ? t7.syn2[t7.sel][j] : t7.syn[t7.sel][j];
            fmt_int(b, (int32_t)v - 15);
            t7_knob(2 + j * 59, T7_INFO_Y - 2, t7.synpage == 2u ? sd2[j] : sd ? SD1[j] : SN[j], v / 2u, b, ink, bg);
        }
        str_cpy(b, sd ? (t7.synpage == 2u ? "SDS 2/2 " : "SDS 1/2 ") : t7.src_kit[t7.sel] >= TR7_NKIT ? "SYNTH " : "SAMPLE: NO SYNTH ", sizeof b);
        t7_tx(4, T7_INFO_Y + 77, 1, b, ink);
        t7_tx(4 + t7_tw(1, b), T7_INFO_Y + 77, 1, t7_snd_name(t7.sel), ink);
        return;
    }
    if (t7.fxpage) {                                   /* FX: four knobs, what is on */
        t7_fx_scene(b, ink, bg);
        return;
    }
    /* TEMPO, TRACK, MODE: the 727's LCD boxes */
    t7_box(2, T7_INFO_Y, 74, 86, "TEMPO", ink);
    fmt_int(b, t7.bpm);
    {
        uint32_t ts = t7_tw(4, b) <= 70 ? 4u : 3u;
        t7_tx(39 - t7_tw(ts, b) / 2, T7_INFO_Y + 32, ts, b, ink);
    }
    t7_box(80, T7_INFO_Y, 158, 44, "TRACK", ink);
    t7_tx(235 - t7_tw(1, t7_kit_name(t7.kit)), T7_INFO_Y + 3, 1, t7_kit_name(t7.kit), ink);
    t7_tx(84, T7_INFO_Y + 12, t7_tw(2, t7_snd_name(t7.sel)) <= 150 ? 2u : 1u, t7_snd_name(t7.sel), ink);
    t7_box(80, T7_INFO_Y + 48, 158, 38, "MODE", ink);
    t7_tx(112, T7_INFO_Y + 51, 1, t7.playing ? "PLAY" : "STOP", ink);
    str_cpy(b, "SHUF ", sizeof b);
    fmt_int(b + 5, t7.shuffle);
    t7_tx(235 - t7_tw(1, b), T7_INFO_Y + 51, 1, b, ink);
    t7_pat_name(b, t7.next_pat);
    if (t7_unsaved())
        str_cpy(b + str_len(b), "*", 4);               /* unsaved edits */
    t7_tx(84, T7_INFO_Y + 61, 2, b, ink);
    if (t7.playing && t7.pat != t7.next_pat) {         /* queued: the one playing */
        t7_pat_name(b, t7.pat);
        str_cpy(b + str_len(b), " PLAYING", 12);
        t7_tx(136, T7_INFO_Y + 62, 1, b, ink);
    } else if (!memcmp(t7.steps[t7.next_pat], T7_FACTORY[t7.bank * T7_NPAT + t7.next_pat], sizeof t7.steps[0])) {
        t7_tx(136, T7_INFO_Y + 62, 1, T7_PAT_NAME[t7.bank * T7_NPAT + t7.next_pat], ink);   /* the factory pattern's name */
    } else {
        t7_tx(136, T7_INFO_Y + 62, 1, "USER", ink);
    }
    {                                                  /* the master knobs (KNOB 1..4 without EDIT) */
        int32_t x = t7_tx(84, T7_INFO_Y + 77, 1, "ALL", ink) + 8;
        const char *const ML[4] = {"V", "P", "D", "C"};
        int32_t mv[4], j;
        mv[0] = t7.mvol;
        mv[1] = t7.mpit;
        mv[2] = t7.mdec;
        mv[3] = t7.mcut;
        for (j = 0; j < 4; j++) {
            fmt_int(b, mv[j]);
            x = t7_tx(t7_tx(x, T7_INFO_Y + 77, 1, ML[j], ink) + 1, T7_INFO_Y + 77, 1, b, ink) + 7;
        }
    }
    if (t7.sel < T7_INST) {                            /* the four knobs: VOL PIT DEC CUT */
        static const char *const KN[4] = {"VOL", "PIT", "DEC", "CUT"};
        int32_t kv[4], j;
        kv[0] = t7.level[t7.sel];
        kv[1] = t7.tune[t7.sel];
        kv[2] = t7.decay[t7.sel];
        kv[3] = t7.cut[t7.sel];
        for (j = 0; j < 4; j++) {
            fmt_int(b, kv[j]);
            t7_tx(t7_tx(84 + j * 38, T7_INFO_Y + 33, 1, KN[j], ink) + 2, T7_INFO_Y + 33, 1, b, ink);
        }
    }
    if (t7.msg_t) {                                    /* a message over the MODE box */
        int32_t w = t7_tw(2, t7.msg) + 10;
        cv_rect(120 - w / 2, T7_INFO_Y + 66, w, 19, ink);
        t7_tx(120 - w / 2 + 5, T7_INFO_Y + 68, 2, t7.msg, bg);
    }
}

/* SEL + OCT: the bank picked, big, over everything: its letter and kit in the kit's colour */
static void t7_bank_box(void)
{
    static const char *const K[T7_NBANK] = {"DRUMS", "LATIN", "SDS", "FM"};
    static const uint8_t L[T7_NBANK] = {1, 0, 3, 4};   /* the bank's kit's layout (its colour) */
    char l[2] = {0, 0};
    uint32_t b = t7.bank % T7_NBANK;
    uint16_t ink = T7_INK, c = T7_LAY_TAG(L[b]);
    l[0] = (char)('A' + b);
    cv_rect(30, 60, 180, 120, c);
    cv_frame(30, 60, 180, 120, ink);
    cv_frame(31, 61, 178, 118, ink);
    cv_frame(32, 62, 176, 116, ink);
    t7_tx(120 - t7_tw(2, "BANK") / 2, 70, 2, "BANK", ink);
    t7_tx(120 - t7_tw(8, l) / 2, 92, 8, l, ink);
    t7_tx(120 - t7_tw(2, K[b]) / 2, 158, 2, K[b], ink);
}

/* the screen, once a frame: 1 = the 727 drew it (Hortator's ui_draw returns) */
static int t7_draw(void)
{
    int sel_mode;
    uint32_t y;
    int32_t oy;
    if (!t7.on)
        return 0;
    sel_mode = t7.picking ? 2 : t7_edit_held() ? 1 : t7_held(B_SCL) ? 3 : 0;   /* 3: SEL (the same menu, the kit) */
    if (ui.force) {                                    /* someone else drew (an update session): all again */
        ui.force = 0;
        t7.force = 1;
    }
    if (t7.msg_t && !--t7.msg_t)
        t7.dirty = 1;
    if (t7.bank_t && !--t7.bank_t)
        t7.dirty = 1;
    if (!t7.force && !t7.dirty && t7.drawn_tick == t7.tick && t7.drawn_sel_mode == sel_mode)
        return 1;
    t7.drawn_tick = t7.tick;
    t7.drawn_sel_mode = (uint8_t)sel_mode;
    t7.dirty = 0;
    t7.force = 0;
    oy = cv_oy;
    cv_oy = 0;
    for (y = 0; y < 240u; y += 120u) {                 /* two strips: the canvas holds 240 x 124 */
        cv_begin_win(0, y, 240, 120, y, T7_BG);
        t7_scene(sel_mode);
        if (t7.bank_t)
            t7_bank_box();
        cv_blit(0, 0);
    }
    cv_oy = oy;
    return 1;
}

static void t7_init(void)
{
    uint32_t g, i;
    for (g = 0; g < T7_NGRP; g++)
        t7.v[g].inst = -1;
    memset(t7.syn, 15, sizeof t7.syn);                 /* the synth knobs: the kit's sound */
    memset(t7.syn2, 15, sizeof t7.syn2);
    memset(t7.usyn2, 15, sizeof t7.usyn2);
    for (i = 0; i < T7_INST * (T7_NUSR + 1u); i++) {   /* ADSR: 0 15 30 30, the sound as is */
        uint8_t *a = i < T7_INST ? t7.adsr[i] : t7.uadsr[(i - T7_INST) / T7_INST][(i - T7_INST) % T7_INST];
        a[0] = 0; a[1] = 15; a[2] = 30; a[3] = 30;
    }
    for (g = 0; g < FX_N * 4u; g++)                   /* the effects' knobs: their defaults */
        t7.fp[g / 4u][g % 4u] = T7_FXP[g / 4u][g % 4u].def;
    if (t7_load())
        t7.saved_crc = t7_crc();                       /* as saved */
    else {
        t7_factory();                                  /* nothing saved yet: the factory bank (unsaved) */
        memcpy(t7_st.steps, t7.steps, sizeof t7_st.steps);
        t7.bank_crc = t7_bank_crc();
        t7_set_kit(0);                                 /* and every key its own sound of kit 1 (not all sound 1) */
    }
    t7.ready = 1;
}
#undef T7_GX
#undef T7_GP
#undef T7_GY
#undef T7_RP
#undef T7_INFO_Y
