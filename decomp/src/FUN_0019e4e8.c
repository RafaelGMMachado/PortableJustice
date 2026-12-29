#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 pad0[0x44]; s32 mode; u8 kind; u8 pad49[3]; f32 bonus; } Info;
typedef struct { u8 pad0[0x308]; Info info; } Skill;
typedef struct { u8 pad0[4]; s8 count; u8 pad5[0xB8 - 5]; } Team;
extern s32 D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern char D_003F89C8[];
extern char D_003D2EA0[];
extern void debug_print(s32, char *, Skill *, s32, s32);

static inline s32 level(s32 r) {
    s32 v = D_003F7F60;
    u32 lim = 4;
    if ((u32)(v - 1) > lim) v = r;
    return v;
}

s32 FUN_0019e4e8(Skill *self, s32 lvl) {
    s32 frames = 30;
    Info *info = &self->info;

    if (info->mode == 1) {
        frames = (s32)(FUN_001ac028(0, info->kind, info, D_003F89C8, D_003A9DE8[(u8)level(lvl)]) * 60.0f);
    }
    debug_print(0x40, D_003D2EA0, self, lvl, frames);
    return 0;
}
