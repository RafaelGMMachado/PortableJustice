/* Volume esquerdo/direito de uma voz da SPU2. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct {
    s8 core;
    s8 voice;
} VoiceMap;

extern VoiceMap D_003A5C68[];
extern f32 D_003F7F7C;
extern s32 D_003F7F84;
asm(".extern D_003F7F7C, 4");
asm(".extern D_003F7F84, 4");

void FUN_001a0c90(s32 cmd, s32 reg, s32 value);

static inline void setBoth(f32 *a, f32 *b, f32 v) { *a = v; *b = v; }
static inline s32 clampVol(f32 v) {
    s32 t = (s32)(v * 16383.0f);
    s32 x = t < 0x4000 ? t : 0x3FFF;
    if (x < 0) x = 0;
    return x;
}

void FUN_001a3c58(s32 voice, f32 left, f32 right) {
    f32 scale;
    s32 l, r, reg;

    if (voice == -1) return;
    scale = D_003F7F7C * 0.026999f;
    left *= scale;
    right *= scale;
    if (D_003F7F84 == 0) {
        setBoth(&left, &right, (left + right) * 0.5f);
    }
    reg = D_003A5C68[voice].core | (D_003A5C68[voice].voice << 1);
    r = clampVol(right);
    l = clampVol(left);
    FUN_001a0c90(1, reg, l);
    FUN_001a0c90(1, reg | 0x100, r);
}
