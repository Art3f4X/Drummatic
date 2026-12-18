/* SPDX-License-Identifier: GPL-3.0-only */
/* Drummatic: the synth drum engine's tables and kits (drummatic.c). No samples: every sound is made from
 * oscillators (sine, triangle, square, six-square "metal"), 2-operator FM, a noise source and a resonant filter,
 * the way an analog modular patch or a DX-style FM drum is built. Tables made by the formulas beside them. */

/* sin(2 pi i / 256), Q15 */
static const int16_t T7S_SIN[256] = {
    0, 804, 1608, 2410, 3212, 4011, 4808, 5602, 6393, 7179, 7962, 8739, 9512, 10278, 11039, 11793,
    12539, 13279, 14010, 14732, 15446, 16151, 16846, 17530, 18204, 18868, 19519, 20159, 20787, 21403, 22005, 22594,
    23170, 23731, 24279, 24811, 25329, 25832, 26319, 26790, 27245, 27683, 28105, 28510, 28898, 29268, 29621, 29956,
    30273, 30571, 30852, 31113, 31356, 31580, 31785, 31971, 32137, 32285, 32412, 32521, 32609, 32678, 32728, 32757,
    32767, 32757, 32728, 32678, 32609, 32521, 32412, 32285, 32137, 31971, 31785, 31580, 31356, 31113, 30852, 30571,
    30273, 29956, 29621, 29268, 28898, 28510, 28105, 27683, 27245, 26790, 26319, 25832, 25329, 24811, 24279, 23731,
    23170, 22594, 22005, 21403, 20787, 20159, 19519, 18868, 18204, 17530, 16846, 16151, 15446, 14732, 14010, 13279,
    12539, 11793, 11039, 10278, 9512, 8739, 7962, 7179, 6393, 5602, 4808, 4011, 3212, 2410, 1608, 804,
    0, -804, -1608, -2410, -3212, -4011, -4808, -5602, -6393, -7179, -7962, -8739, -9512, -10278, -11039, -11793,
    -12539, -13279, -14010, -14732, -15446, -16151, -16846, -17530, -18204, -18868, -19519, -20159, -20787, -21403, -22005, -22594,
    -23170, -23731, -24279, -24811, -25329, -25832, -26319, -26790, -27245, -27683, -28105, -28510, -28898, -29268, -29621, -29956,
    -30273, -30571, -30852, -31113, -31356, -31580, -31785, -31971, -32137, -32285, -32412, -32521, -32609, -32678, -32728, -32757,
    -32767, -32757, -32728, -32678, -32609, -32521, -32412, -32285, -32137, -31971, -31785, -31580, -31356, -31113, -30852, -30571,
    -30273, -29956, -29621, -29268, -28898, -28510, -28105, -27683, -27245, -26790, -26319, -25832, -25329, -24811, -24279, -23731,
    -23170, -22594, -22005, -21403, -20787, -20159, -19519, -18868, -18204, -17530, -16846, -16151, -15446, -14732, -14010, -13279,
    -12539, -11793, -11039, -10278, -9512, -8739, -7962, -7179, -6393, -5602, -4808, -4011, -3212, -2410, -1608, -804,
};
/* decay code c (0..31): 2 ms * 1.32^c to -60 dB; the per-32-sample multiplier, Q16 */
static const uint16_t T7S_DK[32] = {
    5361, 9836, 15578, 22068, 28732, 35090, 40827, 45791, 49949, 53348, 56077, 58236, 59928, 61241, 62256, 63036,
    63633, 64089, 64437, 64702, 64903, 65056, 65172, 65260, 65327, 65377, 65416, 65445, 65467, 65484, 65496, 65506,
};
/* filter code c (0..31): 80 Hz * 1.17^c; the zero-delay state-variable filter's g = tan(pi fc / fs), Q16 */
static const int32_t T7S_G[32] = {
    373, 437, 511, 598, 700, 819, 958, 1121, 1312, 1535, 1796, 2101, 2459, 2877, 3367, 3941,
    4613, 5400, 6324, 7407, 8680, 10177, 11943, 14030, 16508, 19464, 23019, 27338, 32665, 39373, 48081, 59908,
};
/* the 808-style metal: six squares at these ratios (Q16) */
static const uint32_t T7S_HAT[6] = {
    65536, 97164, 117984, 166848, 172379, 255374,
};

enum { T7W_SINE, T7W_TRI, T7W_SQR, T7W_METAL, T7W_BELL2 };   /* BELL2: the cowbell's two squares */
enum { T7N_LP, T7N_BP, T7N_HP };
/* a sound: the tone (wave, freq Hz, pitch sweep in semitones and its decay, FM ratio x4 (0: a 7 Hz vibrato),
 * FM index and its decay (0: held), tone decay, tone level), the noise (level, decay, filter mode, cut-off code,
 * resonance), clap bursts (count, spacing ms). Metal waves go through the noise's filter and envelope. */
typedef struct {
    uint8_t wave;
    uint16_t freq;
    uint8_t sweep, sdec, fmr, fmi, fmd, tdec, tlev;
    uint8_t nlev, ndec, nmode, ncut, nq, burst, bsp;
} t7_syn_t;
#define S(w, f, sw, sd, fr, fi, fd, td, tl, nl, nd, nm, nc, nq, bu, bs) \
    {T7W_##w, f, sw, sd, fr, fi, fd, td, tl, nl, nd, T7N_##nm, nc, nq, bu, bs}
#define T7_NSYN 4u
static const char *const T7_SYN_NAME[T7_NSYN] = {"LATIN", "DRUMS", "ANALOG", "FM"};
static const uint8_t T7_SYN_LAY[T7_NSYN] = {0, 1, 3, 4};
static const t7_syn_t T7_SYN[T7_NSYN][15] = {
    {   /* 727: HBG LBG MHC OHC LCG HTB LTB HAG LAG CAB MRC SWH LWH QUI STC */
        S(SINE, 480, 3, 6, 0, 0, 0, 13, 230, 40, 3, HP, 28, 0, 0, 0),
        S(SINE, 330, 3, 6, 0, 0, 0, 14, 230, 40, 3, HP, 28, 0, 0, 0),
        S(SINE, 310, 4, 5, 0, 0, 0, 11, 230, 70, 3, BP, 24, 60, 0, 0),
        S(SINE, 300, 3, 7, 0, 0, 0, 17, 230, 35, 3, HP, 27, 0, 0, 0),
        S(SINE, 205, 3, 7, 0, 0, 0, 17, 240, 35, 3, HP, 27, 0, 0, 0),
        S(SINE, 420, 2, 6, 6, 30, 16, 18, 210, 60, 8, BP, 24, 100, 0, 0),
        S(SINE, 300, 2, 6, 6, 30, 16, 19, 210, 60, 8, BP, 23, 100, 0, 0),
        S(SINE, 910, 0, 0, 11, 45, 17, 18, 200, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 640, 0, 0, 11, 45, 17, 19, 200, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 100, 0, 0, 0, 0, 0, 0, 0, 220, 13, HP, 27, 0, 0, 0),
        S(SINE, 100, 0, 0, 0, 0, 0, 0, 0, 200, 10, HP, 29, 0, 0, 0),
        S(SINE, 2350, 0, 0, 0, 70, 0, 15, 170, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 2350, 0, 0, 0, 70, 0, 21, 170, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 100, 0, 0, 0, 0, 0, 0, 0, 230, 8, BP, 26, 160, 10, 28),
        S(SINE, 2100, 0, 0, 14, 90, 22, 25, 150, 0, 0, LP, 0, 0, 0, 0),
    },
    {   /* 707: BD1 BD2 SD1 SD2 LT MT HT RIM COW HCP TAM CH OH CRS RID */
        S(SINE, 52, 24, 7, 0, 0, 0, 19, 255, 60, 2, LP, 20, 0, 0, 0),
        S(SINE, 60, 30, 6, 4, 25, 8, 17, 255, 90, 2, LP, 22, 0, 0, 0),
        S(SINE, 185, 7, 8, 0, 0, 0, 13, 110, 150, 16, HP, 22, 0, 0, 0),
        S(SINE, 220, 8, 7, 0, 0, 0, 12, 100, 160, 14, HP, 24, 0, 0, 0),
        S(SINE, 95, 7, 12, 0, 0, 0, 18, 240, 30, 4, LP, 20, 0, 0, 0),
        S(SINE, 135, 7, 12, 0, 0, 0, 18, 240, 30, 4, LP, 21, 0, 0, 0),
        S(SINE, 185, 7, 12, 0, 0, 0, 17, 240, 30, 4, LP, 22, 0, 0, 0),
        S(TRI, 1650, 0, 0, 0, 0, 0, 7, 200, 120, 4, BP, 26, 80, 0, 0),
        S(BELL2, 540, 0, 0, 0, 0, 0, 0, 255, 0, 15, BP, 20, 120, 0, 0),
        S(SINE, 100, 0, 0, 0, 0, 0, 0, 0, 255, 13, BP, 21, 100, 3, 10),
        S(METAL, 1300, 0, 0, 0, 0, 0, 0, 220, 160, 15, HP, 28, 0, 2, 15),
        S(METAL, 400, 0, 0, 0, 0, 0, 0, 255, 110, 9, HP, 26, 0, 0, 0),
        S(METAL, 400, 0, 0, 0, 0, 0, 0, 255, 110, 17, HP, 26, 0, 0, 0),
        S(METAL, 330, 0, 0, 0, 0, 0, 0, 160, 160, 24, HP, 25, 0, 0, 0),
        S(METAL, 520, 0, 0, 0, 0, 0, 0, 220, 40, 24, BP, 27, 80, 0, 0),
    },
    {   /* SDS: BD1 BD2 SD1 SD2 SD3 T1 T2 T3 T4 T5 BOM HH OH CLK RIM */
        S(SINE, 55, 36, 10, 0, 0, 0, 19, 255, 90, 3, LP, 24, 0, 0, 0),
        S(SINE, 45, 40, 12, 0, 0, 0, 21, 255, 60, 3, LP, 22, 0, 0, 0),
        S(SINE, 200, 12, 10, 0, 0, 0, 14, 170, 220, 17, LP, 26, 0, 0, 0),
        S(SINE, 240, 12, 9, 0, 0, 0, 13, 150, 230, 15, BP, 22, 40, 0, 0),
        S(SINE, 170, 24, 12, 0, 0, 0, 15, 190, 160, 15, LP, 25, 0, 0, 0),
        S(SINE, 260, 19, 15, 0, 0, 0, 19, 240, 40, 5, LP, 22, 0, 0, 0),
        S(SINE, 200, 19, 15, 0, 0, 0, 19, 240, 40, 5, LP, 22, 0, 0, 0),
        S(SINE, 155, 19, 15, 0, 0, 0, 20, 240, 40, 5, LP, 21, 0, 0, 0),
        S(SINE, 120, 19, 15, 0, 0, 0, 20, 240, 40, 5, LP, 21, 0, 0, 0),
        S(SINE, 90, 19, 16, 0, 0, 0, 21, 240, 40, 5, LP, 20, 0, 0, 0),
        S(SINE, 70, 24, 18, 0, 0, 0, 23, 255, 30, 4, LP, 18, 0, 0, 0),
        S(SINE, 100, 0, 0, 0, 0, 0, 0, 0, 220, 10, HP, 29, 0, 0, 0),
        S(SINE, 100, 0, 0, 0, 0, 0, 0, 0, 220, 18, HP, 28, 0, 0, 0),
        S(SINE, 3000, 0, 0, 0, 0, 0, 3, 150, 200, 2, BP, 28, 60, 0, 0),
        S(SINE, 900, 0, 0, 6, 50, 6, 7, 220, 0, 0, LP, 0, 0, 0, 0),
    },
    {   /* FM: BD1 BD2 SD1 SD2 LT MT HT WOOD BELL CLAP GLASS HAT OHAT GONG RIDE */
        S(SINE, 60, 18, 8, 4, 120, 7, 18, 255, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 50, 12, 9, 6, 80, 9, 20, 255, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 190, 4, 8, 9, 140, 10, 13, 140, 100, 14, HP, 23, 0, 0, 0),
        S(SINE, 230, 4, 8, 13, 180, 12, 13, 190, 100, 12, BP, 25, 40, 0, 0),
        S(SINE, 110, 5, 12, 6, 60, 14, 18, 240, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 150, 5, 12, 6, 60, 14, 18, 240, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 205, 5, 12, 6, 60, 14, 17, 240, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 900, 0, 0, 14, 70, 5, 8, 230, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 800, 0, 0, 14, 110, 21, 24, 200, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 1100, 0, 0, 23, 200, 6, 6, 80, 230, 13, BP, 22, 90, 4, 10),
        S(SINE, 1500, 0, 0, 28, 60, 18, 22, 180, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 3000, 0, 0, 45, 255, 0, 9, 150, 80, 8, HP, 28, 0, 0, 0),
        S(SINE, 3000, 0, 0, 45, 255, 0, 17, 150, 80, 16, HP, 28, 0, 0, 0),
        S(SINE, 110, 0, 0, 6, 160, 26, 27, 230, 0, 0, LP, 0, 0, 0, 0),
        S(SINE, 600, 0, 0, 20, 140, 24, 25, 170, 40, 20, HP, 27, 0, 0, 0),
    },
};
#undef S

/* ---- the SDS kit (ANALOG): every voice built like a Simmons SDS-800 channel ----
 * a tone oscillator (TONE PITCH) bent up or down as it dies (BEND), a noise source, mixed (NOISE-TONE BALANCE)
 * and sent through one low-pass filter (FILTER PITCH) that opens on the hit and closes again (FILTER SWEEP, as
 * much as the hit is hard: SENSITIVITY), one decay for it all (DECAY), a click on top (CLICK LEVEL). The third
 * control is the drum's own: BASS the click's pitch, SNARE the filter's resonance (a pitched whistle), TOM the
 * second skin (a second oscillator, odd harmonics: bell-like). */
enum { T7D_BASS, T7D_SNARE, T7D_TOM };
typedef struct {
    uint8_t type;
    uint16_t tone, clk;             /* tone pitch, click pitch (Hz) */
    int8_t bend;                    /* semitones: + down as it dies, - up */
    uint8_t bsd, dec;               /* the bend's time, the decay (decay codes) */
    uint8_t fp, fsw, fsd;           /* filter pitch, filter sweep (filter codes above it), the sweep's time */
    uint8_t res, skin, skr;         /* resonance (0..240), second skin level, its ratio x4 */
    uint8_t bal, clv, sens, mode;   /* balance (0 noise .. 255 tone), click level, sensitivity, filter mode */
} t7_sds_t;
#define D(ty, t, c, b, bs, de, fp, fw, fd, re, sk, sr, ba, cl, se, m) \
    {T7D_##ty, t, c, b, bs, de, fp, fw, fd, re, sk, sr, ba, cl, se, T7N_##m}
#define T7_SDS_KIT 2u               /* T7_SYN's kit 3: ANALOG */
static const t7_sds_t T7_SDSV[15] = {   /* BD1 BD2 SD1 SD2 SD3 T1 T2 T3 T4 T5 BOM HH OH CLK RIM */
    D(BASS, 58, 1500, 10, 11, 19, 10, 14, 12, 0, 0, 4, 225, 150, 120, LP),
    D(BASS, 46, 900, 16, 14, 21, 9, 16, 14, 30, 0, 4, 235, 190, 120, LP),
    D(SNARE, 190, 2500, 4, 10, 15, 18, 10, 12, 110, 0, 4, 100, 120, 140, LP),
    D(SNARE, 230, 3000, -3, 10, 14, 20, 9, 11, 190, 0, 4, 80, 100, 140, LP),
    D(SNARE, 260, 3500, 8, 9, 13, 22, 8, 10, 60, 0, 4, 150, 170, 140, LP),
    D(TOM, 260, 1000, 12, 17, 19, 14, 13, 15, 40, 60, 11, 230, 90, 120, LP),
    D(TOM, 200, 1000, 12, 17, 19, 14, 13, 15, 40, 60, 11, 230, 90, 120, LP),
    D(TOM, 155, 1000, 12, 17, 20, 13, 13, 15, 40, 60, 11, 230, 90, 120, LP),
    D(TOM, 120, 1000, 12, 17, 20, 13, 13, 15, 40, 60, 11, 230, 90, 120, LP),
    D(TOM, 90, 1000, 12, 17, 21, 12, 13, 15, 40, 60, 11, 230, 90, 120, LP),
    D(TOM, 68, 600, 24, 18, 23, 11, 18, 17, 30, 40, 11, 245, 120, 120, LP),
    D(SNARE, 400, 6000, 0, 4, 10, 27, 3, 6, 0, 0, 4, 0, 0, 80, HP),
    D(SNARE, 400, 6000, 0, 4, 17, 26, 3, 10, 0, 0, 4, 0, 0, 80, HP),
    D(BASS, 2000, 4000, 0, 4, 5, 28, 3, 4, 0, 0, 4, 230, 220, 60, LP),
    D(SNARE, 850, 2500, 0, 4, 8, 26, 4, 6, 150, 80, 11, 200, 200, 80, LP),
};
#undef D
