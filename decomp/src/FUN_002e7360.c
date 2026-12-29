#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s16 d; s16 pad; s32 (*f)(void *); } VEnt;
typedef struct Other { VEnt *vt; } Other;
typedef struct Actor {
    char pad0[0x488];
    s32 hit;
    char pad48c[0x4AC - 0x48C];
    s32 state;
} Actor;

extern struct { s32 n; } D_003F9B80;
extern f32 D_003FBCC4;
__asm__(".extern D_003F9B80, 4");
extern char D_003E8378[];

s32 FUN_00259e60(Actor *, f32, f32, f32, f32);
unsigned char FUN_002cb438(Actor *);
void FUN_002cae10(Actor *, char *);
void FUN_00122e68(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);
void FUN_002e8960(void *);
void ScriptActor_v26(Actor *, s32, Other *);

static inline s32 flags_of(Other *o)
{
    VEnt *e = (VEnt *)((char *)o->vt + 0x98);
    return e->f((char *)o + e->d);
}

void boss_GorillaGrodd_v26(Actor *self, s32 flags, Other *other)
{
    if (self->hit != 0 && (flags & 1)) {
        self->hit = 0;
        if (++D_003F9B80.n == 5) {
            FUN_002e8960(self);
            D_003F9B80.n = 0;
        }
    }
    if ((flags & 2) && other != 0 && (flags_of(other) & 8)) {
        if ((u32)(self->state - 8) >= 3 && self->state != 5) {
            if (FUN_00259e60(self, D_003FBCC4 * 0.5f, 130.0f, 12.0f, 36.0f) != 0) {
                if (FUN_002cb438(self) != 0x13) {
                    FUN_002cae10(self, D_003E8378);
                    FUN_00122e68(self, 0x32, 1, 0x12, 1000, 50, 0, 101, 0.1f, 0.31f, 0.02f, 50);
                }
            }
        }
    }
    ScriptActor_v26(self, flags, other);
}
