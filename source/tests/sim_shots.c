/* the tutorial's screenshots (tools/make_screenshots.py): the firmware in the host simulator, its screen as PPM */
#include "sim_core.c"
#include <stdio.h>
static void shot(const char *name)
{
    char p[256];
    uint16_t *f = sim_fb();
    FILE *o;
    snprintf(p, sizeof p, "build/shots/%s.ppm", name);
    o = fopen(p, "wb");
    fprintf(o, "P6 240 240 255\n");
    for (int i = 0; i < 240 * 240; i++) {
        uint16_t c = f[i];
        unsigned char rgb[3] = {(unsigned char)((c >> 11) << 3), (unsigned char)(((c >> 5) & 63) << 2), (unsigned char)((c & 31) << 3)};
        fwrite(rgb, 1, 3, o);
    }
    fclose(o);
}
static void run(uint32_t ms) { sim_render(FS * ms / 1000u); }
static void tap(uint32_t b) { sim_btn(b, 1); run(60); sim_btn(b, 0); run(200); }
static void wkey(uint32_t k) { sim_key(STEP_KEY[k], 1); run(60); sim_key(STEP_KEY[k], 0); run(200); }
int main(void)
{
    sim_init(1);
    run(2000);
    tap(B_SAVE); run(4000); t7.msg_t = 0; t7.force = 1; run(200);
    sim_btn(B_SCL, 1); run(100); tap(B_OCTUP); sim_btn(B_SCL, 0); run(150); shot("bank");
    sim_btn(B_SCL, 1); run(100); tap(B_OCTDN); sim_btn(B_SCL, 0); run(300);
    t7.bank_t = 0; t7.msg_t = 0; t7.force = 1; run(300);
    shot("main");
    tap(B_PLAY); run(1500); shot("main-playing"); tap(B_PLAY); run(300);
    sim_btn(B_SCL, 1); run(300); shot("sel-kit"); sim_btn(B_SCL, 0); run(300);
    tap(B_EDIT); shot("edit"); wkey(2); run(200); shot("edit-snare"); tap(B_EDIT);
    tap(B_ENV); shot("env-sds1"); tap(B_ENV); shot("env-sds2"); tap(B_ENV); shot("env-adsr"); tap(B_ENV);
    sim_btn(B_SCL, 1); run(200); wkey(2); sim_btn(B_SCL, 0); run(300);     /* kit 3: DRUMS */
    shot("main-drums");
    tap(B_ENV); shot("env-synth"); tap(B_ENV); tap(B_ENV);
    tap(B_FX); shot("fx"); tap(B_FX);
    tap(B_LFO); shot("kits"); tap(B_LFO);
    draw_boot_title(); draw_boot_frame(40); shot("boot");
    return 0;
}
