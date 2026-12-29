#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *f;
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef struct Actor {
    char pad[0x784];
    s32 kind;               /* 0x784 */
} Actor;

extern struct { u32 seed; } D_003F7278;
extern f32 D_003FBCC4;
extern s32 FUN_002cb490(Base *self);
extern void FUN_002e77e0(Base *self);
extern f32 FUN_002ca258(Base *self);
extern Actor *FUN_002ca6c8(Base *self);
extern s64 actor_get_flags(Actor *o);
extern s32 FUN_002ca5a0(Actor *o, void *p);
extern void FUN_002cb4d0(Base *self);
extern void FUN_002e8128(Base *self);

static inline void *vcall(Base *o, s32 n)
{
    return ((void *(*)(void *))o->vt[n].f)((u8 *)o + o->vt[n].d);
}

static inline f32 fcall(Base *o, s32 n)
{
    return ((f32 (*)(void *))o->vt[n].f)((u8 *)o + o->vt[n].d);
}

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

void FUN_002e7fb8(Base *self)
{
    Actor *o;
    s32 low;

    if (FUN_002cb490(self)) {
        FUN_002e77e0(self);
        return;
    }
    if (FUN_002ca258(self) <= D_003FBCC4) {
        o = FUN_002ca6c8(self);
        if (actor_get_flags(o) & ((s64)0x8000 << 20)) {
            if (o->kind == 1 || o->kind == 0x11) {
                if (FUN_002ca5a0(o, vcall(self, 1)) < 0x33) {
                    low = (s32)(rnd() % 100) < 20;
                    if (fcall((Base *)vcall(self, 41), 11) <= 0.0f) {
                        FUN_002cb4d0(self);
                    } else if (low) {
                        FUN_002e8128(self);
                    }
                }
            }
        }
    }
}
