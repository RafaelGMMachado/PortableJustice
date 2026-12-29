#include "../include/function_names.h"
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;
typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct VEnt {
    s16 d;
    s16 pad;
    f32 (*fn)();
} VEnt;

typedef struct Self {
    VEnt *vt;
    char pad4[0x40 - 4];
    u64 lo : 50;
    u64 id : 8;
    u64 hi : 6;
    char pad48[0x58 - 0x48];
    s32 words[2];
    u64 state : 3;
    u64 rest : 29;
} Self;

extern s32 FUN_002a0968(Self *);

/* Serializa o estado em palavras e devolve quantos bytes escreveu. */
static inline u32 low6(u8 v) { return v & 0x3F; }
s32 Spawner_v28(Self *self, s32 *out)
{
    s32 *p = out;
    s32 *start;
    s32 i;

    self->state = FUN_002a0968(self);
    start = out;
    for (i = 0; i < 3; i++) {
        *p++ = ((s32 *)((char *)self + 0x58))[i];
    }
    *(f32 *)p++ = self->vt[5].fn((char *)self + self->vt[5].d);
    *(f32 *)p++ = *(f32 *)((char *)self + 0x64);
    *p++ = (u32)low6(self->id);
    return (char *)p - (char *)start;
}
