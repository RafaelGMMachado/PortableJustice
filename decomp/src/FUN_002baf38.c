/* Hypothesis: FUN_002baf38(self, actor) does a one-time kick: copies a position from an actor
   sub-object and pushes it by a random speed along a random angle in the xy plane.
   D_003F7278 is the game's LCG seed. */
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef f32 (*GetF)(void *);

typedef struct Self {
    char pad0[8];
    V3 pos;        /* 0x08 */
    s32 done;      /* 0x14 */
} Self;

extern u32 D_003F7278;
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

static inline void *vcall(void *o, s32 n)
{
    VEnt *e = &((Base *)o)->vt[n];

    return e->f((char *)o + e->d);
}

static inline f32 vcallf(void *o, s32 n)
{
    VEnt *e = &((Base *)o)->vt[n];

    return ((GetF)e->f)((char *)o + e->d);
}

static inline u32 rnd_next(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278;
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

void FUN_002baf38(Self *self, void *actor)
{
    void *src = vcall(vcall(actor, 36), 13);

    if (self->done == 0) {
        f32 speed;
        s32 ang;
        V3 vel;
        V3 dir;

        self->pos = *(V3 *)vcall(src, 11);
        speed = vcallf(src, 9);
        speed *= (f32)(s32)(rnd_next() >> 16) * (1.0f / 65536.0f);
        ang = (s32)rnd_next() >> 16;
        v3_set(&dir, FUN_00142c98(ang), FUN_00142d50(ang), 0.0f);
        v3_scale(&vel, &dir, speed);
        v3_add(&self->pos, &self->pos, &vel);
        self->done = 1;
    }
}
