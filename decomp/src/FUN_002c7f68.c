#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Gun {
    char pad0[0x194];
    s32 busy;               /* 0x194 */
} Gun;

typedef struct Self {
    char pad0[0x4BC];
    s32 time;               /* 0x4BC */
    char pad4C0[0x14];
    s32 cur;                /* 0x4D4 */
    char pad4D8[0x14];
    void *fx[4];            /* 0x4EC */
    s32 alive[6];           /* 0x4FC */
    Gun *gun[6];            /* 0x514 */
    V3 muzzle[6][2];        /* 0x52C */
    char padBC[0x14];
    s32 timer1;             /* 0x5D0 */
    s32 timer2;             /* 0x5D4 */
    char pad5D8[0x50];
    s32 sound;              /* 0x628 */
} Self;

extern void FUN_002a8330(void *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_001a4038(s32);
extern s32 FUN_00188c60(void *);
extern void FUN_002a4b10(Gun *, V3 *, s32);

static inline s32 alive(Self *self, s32 i)
{
    return ((Self *)((s32 *)self + i))->alive[0];
}

static inline void show(Self *self)
{
    void **fx = self->fx;
    void **p;

    FUN_002a8330(self->fx[self->cur], 1);
    p = &fx[self->cur];
    FUN_00188fd0(*p, actor_get_flags(*p) | 0x200);
}

static inline void hide(Self *self)
{
    void **fx = self->fx;
    void **p;

    FUN_002a8330(self->fx[self->cur], 0);
    p = &fx[self->cur];
    FUN_00188fd0(*p, actor_get_flags(*p) & ~0x200);
}

static inline s32 after(Self *self, s32 t)
{
    return self->time > t;
}

static inline void shoot(Self *self, s32 i, s32 *timer, s32 delay)
{
    if (++*timer > delay && alive(self, i)) {
        Gun **guns = self->gun;
        Gun **g = &guns[i];

        if ((*g)->busy)
            return;
        FUN_002a4b10(*g, &self->muzzle[i][FUN_00188c60(self) & 1], 1);
        *timer = FUN_00188c60(self) % 300;
    }
}

static inline void step(Self *self, s32 i, s32 j, s32 start)
{
    if (self->time >= start) {
        if (self->time == start)
            hide(self);
        if (after(self, 90)) {
            shoot(self, i, &self->timer1, 300);
            shoot(self, j, &self->timer2, 300);
        }
    }
}

/* Controla os dois canais de tiro. Nomes são hipóteses. */
s32 FUN_002c7f68(Self *self, s32 i, s32 j)
{
    s32 dj = !alive(self, j);

    if (!alive(self, i) && dj) {
        show(self);
        if (self->sound >= 0) {
            FUN_001a4038(self->sound);
            self->sound = -1;
        }
        return 1;
    }
    step(self, i, j, 30);
    return 0;
}
