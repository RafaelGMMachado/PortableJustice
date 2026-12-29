#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct { s16 d; s16 i; void *f; } VEnt;

typedef struct {
    VEnt *vt;
    char pad004[0x48C];
    s32 time;
    char pad494[0x38];
    s32 state;
    const void *anim;
    char pad4D4[0xC];
    V3 dir;
    char pad4EC[0x34];
    char m520[4];
} Self;

extern const char D_003E7960[];
extern void FUN_00259670(Self *, s32, V3 *);
extern void FUN_002ddd70(Self *, V3 *, V3 *);
extern void FUN_002dd2d8(Self *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_002dd140(Self *self)
{
    V3 a;
    V3 b;
    V3 c;
    V3 u;
    V3 w;
    f32 len;

    {
        VEnt *e = &self->vt[2];
        ((void (*)(void *, void *))e->f)((char *)self + e->d, self->m520);
    }
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 0.0f, 0.0f);
    FUN_00259670(self, 9, &a);
    FUN_00259670(self, 0x13, &b);
    len = self->time * 480.0f / 60.0f;
    v3_mul(&u, &self->dir, len);
    v3_add(&c, &a, &u);
    FUN_002ddd70(self, &a, &c);
    v3_mul(&w, &self->dir, len);
    v3_add(&c, &b, &w);
    FUN_002ddd70(self, &b, &c);
    if (self->time >= 0x3C) {
        self->state = 3;
        self->anim = D_003E7960;
        FUN_002dd2d8(self);
    }
}
