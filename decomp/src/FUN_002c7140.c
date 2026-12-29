#include "../include/common.h"

/* Atualização de IA: escolhe o ataque pela distância (FUN_002ca018), com cooldown e sorteio. */

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    VEnt *vt;            /* 0x000 */
    char pad004[0x4B4];
    s32 timer;           /* 0x4B8 */
    char pad4BC[0x10C];
    s32 alert;           /* 0x5C8 */
    s32 f5CC;            /* 0x5CC */
    char pad5D0[0x4C];
    s32 lastAttack;      /* 0x61C */
} Self;

extern u32 D_003F7278;
extern s32 D_003F736C;
extern char D_003E6CD0[];
extern char D_003E6CE8[];

extern f32 FUN_002ca018(Self *, s32);
extern s32 FUN_002ca3d0(Self *, s32);
extern void FUN_002cae10(Self *, const char *);
extern s32 FUN_002cb4b0(Self *);
extern void FUN_002c5c98(Self *);
extern s32 FUN_00188c60(Self *);
extern void FUN_002cb3a8(Self *, s32);
extern void FUN_002cac98(Self *);
extern void FUN_002c63b0(Self *);
extern void FUN_002ca790(Self *, s32, s32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline s32 percent(void)
{
    return rnd() % 100;
}

static inline void notify(Self *self, s32 what)
{
    VEnt *e = &self->vt[36];
    Obj *a = ((Obj *(*)(void *))e->fn)((char *)self + e->delta);
    VEnt *e2 = &a->vt[7];
    Obj *b = ((Obj *(*)(void *))e2->fn)((char *)a + e2->delta);
    VEnt *e3 = &b->vt[5];

    ((void (*)(void *, Self *, s32))e3->fn)((char *)b + e3->delta, self, what);
}

static inline void melee(Self *self)
{
    if (percent() < 80) {
        FUN_002cb3a8(self, FUN_00188c60(self) & 1);
    } else {
        FUN_002cae10(self, D_003E6CE8);
        FUN_002cac98(self);
    }
}

void FUN_002c7140(Self *self)
{
    f32 dist = FUN_002ca018(self, 3);

    if (self->alert == 0 && self->f5CC == 0) {
        if (dist < 180.0f) {
            FUN_002cae10(self, D_003E6CD0);
            self->timer = 0;
            self->alert = 1;
        }
    } else {
        s32 lim = 120;
        if (self->timer < lim) return;
        if (self->timer == lim) {
            notify(self, 1);
        }
        if (dist < 96.0f && D_003F736C - self->lastAttack >= 120) {
            if (FUN_002cb4b0(self)) {
                if (percent() < 50) {
                    FUN_002c5c98(self);
                    self->lastAttack = D_003F736C;
                } else if (FUN_002ca3d0(self, 3) < 30) {
                    melee(self);
                    self->lastAttack = D_003F736C;
                }
            }
        } else if (dist < 144.0f) {
            if (D_003F736C - self->lastAttack >= 120 && FUN_002ca3d0(self, 3) < 30) {
                melee(self);
                self->lastAttack = D_003F736C;
            }
        } else if (dist >= 144.0f && dist < 180.0f && D_003F736C - self->lastAttack >= 180) {
            FUN_002c63b0(self);
            self->lastAttack = D_003F736C;
        } else if (FUN_002cb4b0(self)) {
            notify(self, 2);
            FUN_002ca790(self, 3, 0);
        }
    }
}
