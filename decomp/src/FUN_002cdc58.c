#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct Target { u8 pad0[0x3DC]; s32 flying; } Target;
typedef struct Self {
    u8 pad0[0x510];
    s32 level;
    u8 pad514[0x534 - 0x514];
    f32 range;
    s32 kind;
    s32 next;
    s32 timer;
} Self;

extern u32 D_003F7278;
asm(".extern D_003FBBA0, 4");
extern s32 D_003FBBA0;
asm(".extern D_003FBBA4, 4");
extern s32 D_003FBBA4;
asm(".extern D_003FBBA8, 4");
extern s32 D_003FBBA8;
asm(".extern D_003FBBAC, 4");
extern s32 D_003FBBAC;
asm(".extern D_003FBBB0, 4");
extern s32 D_003FBBB0;
asm(".extern D_003FBBB4, 4");
extern s32 D_003FBBB4;

s32 FUN_002cb490(Self *);
void FUN_002cb4d0(Self *);
void FUN_002ca790(Self *, s32, s32);
f32 FUN_002ca258(Self *);
s32 FUN_002ca338(Self *);
u32 FUN_00188c60(Self *);
Target *FUN_002ca6c8(Self *);
u64 actor_get_flags(Target *);
void FUN_002cb3a8(Self *, s32);
void FUN_002cedd0(Self *, s32);
void FUN_002ce218(Self *, s32);
void FUN_002cf648(Self *, s32);

static inline u32 roll100(Self *self) {
    return FUN_00188c60(self) % 100u;
}

static inline s32 roll(Self *self) {
    return (u16)roll100(self);
}

static inline u32 rnd(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline s32 iabs(s32 v) {
    return v < 0 ? -v : v;
}

/* Escolhe o proximo ataque (nomes hipoteticos). Os pares D_003FBBxx sao o ultimo
 * sorteio de cada ramo e a marca de "ja inicializado". */
void FUN_002cdc58(Self *self) {
    f32 dist;

    if (FUN_002cb490(self)) {
        FUN_002cb4d0(self);
        FUN_002ca790(self, 3, 0);
    }
    self->timer++;
    dist = FUN_002ca258(self);
    if (dist < self->range) {
        s32 n = 100;

        if (self->timer >= n) {
            if (FUN_002ca338(self) < 20) {
                Target *t;

                {
                    s32 k = (self->kind + (s32)(FUN_00188c60(self) & 1) + 1) % 3;

                    self->timer = 0;
                    self->next = k;
                    self->kind = k;
                }
                t = FUN_002ca6c8(self);
                if (t && (actor_get_flags(t) & ((u64)0x8000 << 20))) {
                    if (t->flying) self->next = 3;
                }
                FUN_002cb3a8(self, self->next);
            } else if (self->timer > 120 && self->level >= 2) {
                s32 r = roll(self);

                if (!D_003FBBA4) {
                    D_003FBBA0 = r;
                    D_003FBBA4 = 1;
                }
                if (iabs(r - D_003FBBA0) < 50) r = roll(self);
                if (r > 60) FUN_002cedd0(self, 1);
                D_003FBBA0 = r;
            }
        }
    } else if (self->timer > 120) {
        FUN_002ca790(self, 3, 0);
        if (self->level == 1 && dist > 180.0f) {
            if ((s32)(rnd() % 100u) < 25) {
                FUN_002ce218(self, 1);
            } else {
                self->timer = 0;
            }
        }
        if (self->level == 2) {
            s32 r = roll(self);

            if (!D_003FBBAC) {
                D_003FBBA8 = r;
                D_003FBBAC = 1;
            }
            if (iabs(r - D_003FBBA8) < 50) r = roll(self);
            if (dist > 144.0f) {
                if (r < 30) {
                    FUN_002ce218(self, 1);
                } else if (r < 60) {
                    FUN_002cedd0(self, 1);
                } else {
                    self->timer = 0;
                }
            }
            D_003FBBA8 = r;
        }
        if (self->level >= 3) {
            s32 r = roll(self);

            if (!D_003FBBB4) {
                D_003FBBB0 = r;
                D_003FBBB4 = 1;
            }
            if (iabs(r - D_003FBBB0) < 30) r = roll(self);
            if (dist > 144.0f) {
                if (r < 20) {
                    FUN_002ce218(self, 1);
                } else if (r < 40) {
                    FUN_002cedd0(self, 1);
                } else if (r < 60) {
                    FUN_002cf648(self, 1);
                } else {
                    self->timer = 0;
                }
            }
            D_003FBBB0 = r;
        }
    }
}
