/* QEMU test of the full game video path: simpledrm + fbdev (firmware) and
 * PPSSPP on SDL2 kmsdrm/Mesa, with the DRM handoff on HOME.
 * "SNAP <name>" asks the host to dump the scanout memory (QEMU pmemsave). */
#define _start xmb_real_start
#include "../../ui/xmb_fb.c"
#undef _start

static void say(const char *s) { long n = 0; while (s[n]) n++; sc3(4, 1, (long)s, n); }
static void set_pin(int pin, int v) {
    volatile uint32_t *w = (volatile uint32_t *)(gpio_base + 0x500 + ((pin >> 4) << 4));
    if (v) *w |= 1u << (pin & 15); else *w &= ~(1u << (pin & 15));
}
static void tap(int pin, int wait_before) { sleep_ms(wait_before); set_pin(pin, 1); sleep_ms(150); set_pin(pin, 0); }
static void snap(const char *name) { say("SNAP "); say(name); say("\n"); sleep_ms(1500); }

/* Exercise both directions against the real ALSA control in simulate mode. */
static int test_side_keys(void) {
    unsigned now = 100;
    audio_vol = 0;
    audio_apply_hw_volume();
    volume_sample(0, now);
    for (int pass = 0; pass < 2; pass++) {
        int dir = pass ? -1 : 1, key = pass ? 2 : 1;
        for (int step = 1; step <= 8; step++) {
            now += step == 2 ? 420 : 120;
            volume_sample(key, now);
            int want = pass ? 8 - step : step;
            if (au_ctl_read("Master Playback Volume") != want) return 0;
            volume_sample(key, now + 10);
            if (audio_vol != want) return 0;
        }
        volume_sample(key, now += 420);
        if (audio_vol != (dir > 0 ? 8 : 0)) return 0;
        volume_sample(0, ++now);
    }
    audio_vol = 6;
    audio_apply_hw_volume();
    return power_sample(1, 0) == POWER_NONE && power_sample(0, 100) == POWER_NONE &&
           power_sample(1, 200) == POWER_NONE && power_sample(0, 250) == POWER_SHORT &&
           power_sample(1, 300) == POWER_NONE && power_sample(-1, 900) == POWER_NONE &&
           power_sample(1, 1799) == POWER_NONE && power_sample(1, 1800) == POWER_LONG &&
           power_sample(1, 2200) == POWER_NONE && power_sample(0, 2300) == POWER_NONE;
}

void _start(void) {
    long a = sc6(192, 0, 4096, 3, 0x21 /* MAP_SHARED|MAP_ANONYMOUS */, -1, 0);
    gpio_base = (volatile uint8_t *)a;
    init_gpio_baseline();
    int fd = (int)sc3(5, (long)"/dev/fb0", 2, 0);
    long addr = sc6(192, 0, FB_BYTES, 3, 1, fd, 0);
    uint16_t *fb = (addr < 0 && addr > -4096) ? (uint16_t *)0 : (uint16_t *)addr;
    say(fd >= 0 && fb ? "FB0_OK\n" : "FB0_FAIL\n");

    /* 0. Firmware UI sound on DL2 (raw ALSA), then the PCM must close when quiet. */
    init_sin(); /* done by the real UI in _start */
    mt6592_audio_init(-1);
    say(test_side_keys() ? "SIDE_KEYS_PASS\n" : "SIDE_KEYS_FAIL\n");
    say(audio_ok ? "UI_AUDIO ok=1\n" : "UI_AUDIO ok=0\n");
    audio_play_tone(880, 1320, 700, 9000);
    for (int t = 0; t < 250; t++) { mt6592_audio_pump(); sleep_ms(12); }
    say(pcm_fd < 0 ? "UI_AUDIO closed=1\n" : "UI_AUDIO closed=0\n");

    /* 1. A game that ends by itself must bring us back without any PPSSPP screen. */
    gs_session(fd, fb, "/system/ppsspp/PPSSPPSDL", "/t/cpu_alu.prx", 1);
    say("RUN1_END\n");

    /* 2. Orientation: text demo, one frame. */
    if (sc1(2, 0) == 0) {
        sleep_ms(30000);
        snap("text");
        tap(GS_PIN_HOME, 0);
        tap(83, 1500);
        tap(167, 500);
        sc1(248, 0);
    }
    gs_session(fd, fb, "/system/ppsspp/PPSSPPSDL", "/t/HelloWorldPSP.pbp", 1);
    say("RUN2_END\n");

    /* 3. A running 3D demo: HOME -> dialog on our fbdev, Cerchio -> back, HOME+SI -> quit. */
    if (sc1(2, 0) == 0) {
        sleep_ms(40000);
        snap("game1");
        sleep_ms(1000);
        snap("game2");
        tap(GS_PIN_HOME, 0);
        sleep_ms(1500);
        snap("dialog");
        tap(92, 0);
        sleep_ms(6000);
        snap("resumed1");
        sleep_ms(1000);
        snap("resumed2");
        tap(GS_PIN_HOME, 0);
        tap(83, 1500);
        tap(167, 500);
        sc1(248, 0);
    }
    gs_session(fd, fb, "/system/ppsspp/PPSSPPSDL", "/t/cube.pbp", 1);
    say("RUN3_END\n");

    /* 4. Game audio: PSPSDK polyphonic sample through SDL2 -> alsa-lib plug -> DL1. */
    if (sc1(2, 0) == 0) {
        tap(GS_PIN_HOME, 40000);
        tap(83, 1500);
        tap(167, 500);
        sc1(248, 0);
    }
    gs_session(fd, fb, "/system/ppsspp/PPSSPPSDL", "/t/polyphonic.elf", 1);
    say("RUN4_END\n");
    sleep_ms(3000); /* let the driver power off after the last close */
    int status = 0;
    sc4(114, -1, (long)&status, 0, 0);
    sleep_ms(500);
    sc4(88, 0xfee1deadL, 672274793L, 0x4321fedcL, 0);
}
