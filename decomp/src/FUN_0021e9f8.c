/* FUN_0021e9f8 (MagicFire): um quadro: encolhe o raio, solta partículas e queima quem está perto. Nomes são
 * hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE {
    s16 d;
    s16 pad;
    void *f;
} VE;

typedef struct Handle {
    void *p;
} Handle;

/* Luz pontual, registrada numa lista por FUN_00173128. */
typedef struct Light {
    void *next;         /* 0x00 */
    void *prev;         /* 0x04 */
    u8 f8;
    u8 f9;
    s16 r0, g0, b0, a0; /* 0x0A */
    s16 r1, g1, b1, a1; /* 0x12 */
    s16 pad1A;
    f32 range0, inv0;   /* 0x1C */
    f32 range1, inv1;   /* 0x24 */
    f32 f2C;
    V3 pos;             /* 0x30 */
} Light;

/* MagicFire: fogo mágico no chão. */
typedef struct Self {
    VE *vt;             /* 0x00 */
    char p4[0x54];
    V3 pos;             /* 0x58 */
    f32 radius0;        /* 0x64 */
    f32 radius;         /* 0x68 */
    f32 damage;         /* 0x6C */
    s32 total;          /* 0x70 */
    s32 tick;           /* 0x74 */
    s32 f78;            /* 0x78 */
    Light light;        /* 0x7C */
    Handle owner;       /* 0xB8 */
} Self;

extern char D_006C58A8[];
extern char D_006C5900[];
extern V3 FUN_00188d68(Self *);
extern f32 FUN_00188c88(Self *);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void magic_fire_hurt(Self *);
extern void FUN_00182110(Self *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void light_range(Light *l, f32 r)
{
    f32 inv = 1.0f / (r * r);

    l->range1 = r;
    l->range0 = r;
    l->inv0 = inv;
    l->inv1 = inv;
}

void MagicFire_v23(Self *self)
{
    V3 vel;
    V3 p;
    V3 t;
    V3 d;
    V3 d2;
    s32 n;
    s32 i;
    s32 j;

    self->radius = self->radius0 + (self->radius0 * 0.25f - self->radius0) * ((f32)self->tick / (f32)self->total);
    light_range(&self->light, self->radius * 6.0f);
    v3_set(&vel, 0.0f, 0.0f, 5.0f);
    n = (s32)self->radius / 5;
    for (i = 0; i < (s32)(f32)n; i++) {
        d = FUN_00188d68(self);
        v3_scale(&t, &d, self->radius);
        v3_add(&p, &self->pos, &t);
        d2 = FUN_00188d68(self);
        v3_scale(&t, &d2, 2.0f);
        vel = t;
        vel.z += FUN_00188c88(self) * 10.0f;
        if (vel.z < 0.0f)
            vel.z = -vel.z;
        particle_add(D_006C58A8, &p, &vel, 0.0f);
        for (j = 0; j < 10; j++)
            particle_add(D_006C5900, &p, &vel, 0.0f);
    }
    magic_fire_hurt(self);
    self->tick++;
    if (self->tick > self->total)
        FUN_00182110(self);
}
