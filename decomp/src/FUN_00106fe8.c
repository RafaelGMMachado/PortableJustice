/* Toca o som de um evento, com nota, volume e atraso sorteados. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s32 f0;
    s16 sound;
    s16 f6;
    s8 group;
    u8 f9;
    s8 volume;
    s8 volumeRange;
    s8 pitch;
    s8 pitchRange;
    s8 delayRange;
    u8 variant;
} Event;

extern struct { u32 seed; } D_003F7278;
extern s16 D_00697908[];
extern f32 D_004BFB78[];
extern char D_003C9880[];

void debug_print(s32, const char *, ...);
f32 lib_powf(f32, f32);
f64 lib_fptodp(f32) __attribute__((const));
void sound_play(void *, V3 *, f32, f32, f32);

static inline s32 rnd16(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline s32 clamp7(s32 x) {
    if (x < 0) x = 0;
    if (x > 0x7F) x = 0x7F;
    return x;
}

void anim_play_event_sound(void *snd, V3 *pos, Event *e, s32 variant)
{
    s32 pitch, vol;
    f32 v, p, delay;

    if (snd == 0) return;
    pitch = (e->pitch + D_00697908[variant]) * 2;
    if (e->pitchRange > 0) {
        pitch += rnd16() % (e->pitchRange * 4 + 1) - e->pitchRange * 2;
    }
    pitch += 0x40;
    vol = e->volume + 0x40;
    if (pitch < 0) pitch = 0;
    if (vol < 0) vol = 0;
    if (pitch >= 0x80) pitch = 0x7F;
    if (vol >= 0x80) vol = 0x7F;
    p = D_004BFB78[pitch];
    v = D_004BFB78[vol];
    if (e->volumeRange > 0) {
        v *= lib_powf(1.0594631f, (f32)(rnd16() % (e->volumeRange * 16) - e->volumeRange * 8) * 0.125f);
    }
    {
        const char *fmt = D_003C9880;
        s32 sound = e->sound;
        f64 dp = lib_fptodp(p);
        s32 base = D_00697908[variant];
        s32 a = e->pitch;
        s32 b = e->pitchRange;
        f64 dv = lib_fptodp(v);
        debug_print(8, fmt, sound, dp, variant, base, a, b, dv);
    }
    if (e->delayRange != 0) {
        delay = (f32)(rnd16() % (e->delayRange + 1)) * EE_CONST(1.0f / 60.0f);
    } else {
        delay = 0.0f;
    }
    sound_play(snd, pos, v, p, delay);
}
