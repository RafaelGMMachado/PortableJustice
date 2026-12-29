#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef struct Self { u8 pad0[0x18]; u8 type; u8 pad1[0x1B]; s32 flags; } Self;

static inline s32 chk(Self *s) {
    s32 t = s->type;
    return (t >= 1 && t <= 8) || t == 0x13 || t == 0x14 || t == 0;
}

static inline s32 bit(Self *s) { return ((s->flags >> 3) ^ 1) & 1; }

s32 StandardAction_v12(Self *self) {
    s32 a = chk(self);
    s32 v = bit(self);
    return a && v;
}
