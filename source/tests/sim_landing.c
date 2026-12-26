/* the landing page's demos (tools/make_demos.py): four bars of a kit out of the firmware in the host simulator.
 *   sim_landing <kit> <bank> <bpm> <p0> <p1> <p2> <p3> <out>
 * writes out.pcm (float stereo: 1 bar lead-in, the 4 bars, 1 bar more), out.rgb (64 screens, one a step) and
 * prints: the sample rate, the loop's first and last sample, and the 16 step keys' lights a step. */
#include "sim_core.c"
#include <stdio.h>
#include <stdlib.h>
static uint32_t light(uint32_t k)                       /* a step key's light, as t7_leds: the line, the playing step inverted */
{
    return ((t7.steps[t7.next_pat][t7.sel] >> k) & 1u) != (uint32_t)(t7.playing && k == t7.step);
}
int main(int argc, char **argv)
{
    char nm[256];
    uint32_t pat[4], n = 0, seen = 0, last = 99, at = 0, bar = 0, shot = 0, i, first = 0, end = 0, sm;
    FILE *a, *v;
    if (argc < 9)
        return 2;
    for (i = 0; i < 4u; i++)
        pat[i] = (uint32_t)atoi(argv[4 + i]);
    snprintf(nm, sizeof nm, "%s.pcm", argv[8]); a = fopen(nm, "wb");
    snprintf(nm, sizeof nm, "%s.rgb", argv[8]); v = fopen(nm, "wb");
    if (!a || !v)
        return 3;
    sim_init(1);
    for (i = 0; i < 200u; i++)
        sim_render(256);
    t7_set_bank((uint32_t)atoi(argv[2]));
    t7_set_kit((uint32_t)atoi(argv[1]));
    t7.bpm = (int16_t)atoi(argv[3]);
    t7.pat = t7.next_pat = (uint8_t)pat[3];
    t7.bank_t = 0; t7.msg_t = 0; t7.force = 1;
    for (i = 0; i < 400u; i++)
        sim_render(256);
    t7.msg_t = 0;
    sm = (uint32_t)FS * 15u / (uint32_t)t7.bpm;
    sim_btn(B_PLAY, 1);
    printf("{\"leds\":[");
    while (bar < 7u) {                                  /* bar 1: the lead-in; 2..5: the loop; 6: after it */
        uint32_t got;
        if (t7.playing && t7.step != last) {
            last = t7.step; at = n; seen++; shot = 0;
            if (!last) {
                bar++;
                if (bar == 2u) first = n;
                if (bar == 6u) end = n;
            }
        }
        if (seen && !shot && n - at > sm * 6u / 10u) {  /* late in the step: the screen has it */
            shot = 1;
            if (bar >= 2u && bar <= 5u) {
                uint32_t m = 0;
                for (i = 0; i < 240u * 240u; i++) {
                    uint16_t c = sim_fb()[i];
                    unsigned char rgb[3] = {(unsigned char)((c >> 11) * 255 / 31), (unsigned char)(((c >> 5) & 63) * 255 / 63), (unsigned char)((c & 31) * 255 / 31)};
                    fwrite(rgb, 1, 3, v);
                }
                for (i = 0; i < 16u; i++)
                    m |= light(i) << i;
                printf("%s%u", bar == 2u && !last ? "" : ",", m);
            }
            if (last == 15u && bar <= 5u)
                t7.next_pat = (uint8_t)pat[bar <= 4u ? bar - 1u : 0];
        }
        sim_render(64);
        got = 64;
        if (seen) {
            fwrite(sim_audio(), 8, got, a);
            n += got;
        }
        if (seen == 1u)
            sim_btn(B_PLAY, 0);
    }
    printf("],\"fs\":%u,\"first\":%u,\"end\":%u,\"step\":%u}\n", (unsigned)FS, first, end, sm);
    fclose(a); fclose(v);
    return 0;
}
