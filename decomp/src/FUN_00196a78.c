#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Shake {
    s32 camera;    /* 0x00 */
    f32 seconds;   /* 0x04 */
    f32 base;      /* 0x08 */
    f32 delta;     /* 0x0C */
    f32 strength;  /* 0x10 */
    s32 frame;     /* 0x14 */
    s32 attackEnd; /* 0x18 */
    s32 peakEnd;   /* 0x1C */
} Shake;

typedef struct Player {
    char pad00[0xC];
    f32 health;    /* 0x0C */
    char pad10[0x5C];
    void *actor;   /* 0x6C */
    s32 f70;       /* 0x70 */
    char pad74[0x44];
} Player;

extern s32 D_003F786C;
extern f32 D_003FAC08;
extern s32 D_003FABF4;
extern s32 D_003FABE8[2];
extern Player D_006C2D60[];
extern signed char player_pad_index(s32);
extern void FUN_00189ff8(s32, f32, f32);

s32 FUN_00196a78(Shake *self)
{
    s32 i;

    if (D_003F786C != 0) {
        return 0;
    }
    self->frame++;
    if (self->frame >= self->attackEnd) {
        if (self->frame <= self->peakEnd) {
            self->strength = self->base;
            if (self->frame == self->peakEnd) {
                self->delta = -self->delta;
            }
        }
    }
    if (self->camera != 0) {
        if (D_003FAC08 < self->strength) {
            if (self->strength > 15.0f) {
                D_003FAC08 = 3.75f;
            } else {
                D_003FAC08 = self->strength * 0.25f;
            }
        }
    }
    for (i = 0; i < D_003FABF4; i++) {
        s32 n = D_003FABE8[i];

        if (D_006C2D60[n].actor != 0 && D_006C2D60[n].health > 0.0f && D_006C2D60[n].f70 == 0) {
            FUN_00189ff8(player_pad_index(n), 1.0f, self->strength * 3.0f / 60.0f);
        }
    }
    if (self->frame >= (s32)(self->seconds * 60.0f)) {
        return -1;
    }
    self->strength += self->delta;
    return 0;
}
