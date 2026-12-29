/* FUN_001f1c20 (EffectTimestop): 30 particulas na borda da esfera, em angulos sorteados. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char anim[0x2C0];       /* 0x0A8 */
    s32 player;             /* 0x368 */
    char p36C[0x38C];
    char powers[0x8C];      /* 0x6F8 */
    s32 action;             /* 0x784 */
} Actor;

/* EffectTimestop (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x04 */
    char *vt;               /* 0x08 */
    s32 state;              /* 0x0C */
    V3 pos;                 /* 0x10 */
    f32 radius;             /* 0x1C */
    f32 maxRadius;          /* 0x20 */
    s32 height;             /* 0x24 */
    s32 power;              /* 0x28 */
    s32 timer;              /* 0x2C */
    s32 end;                /* 0x30 */
    s32 duration;           /* 0x34 */
    s32 sound;              /* 0x38 */
    f32 f3C;                /* 0x3C */
    char p40[0x18];
    Handle target[32];      /* 0x58 */
    Actor *o;               /* 0xD8 */
} Self;

typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
extern struct { u32 v; } D_003F7278; /* semente do gerador (objeto no C++) */

static inline u32 rnd(void)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return D_003F7278.v >> 16;
}

extern V3 D_004D5838;
extern char D_006C4118[];
extern char D_006C4220[];
extern void FUN_001f1c20(Self *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

void FUN_001f1c20(Self *self)
{
    s32 i;

    for (i = 0; i < 30; i++) {
        u16 ang = rnd() % 0xFFFE;
        V3 dir;
        V3 p;
        V3 vel;
        f32 z;

        v3_set(&dir, FUN_00142c98(ang), FUN_00142d50(ang), 0.0f);
        z = dir.z;
        v3_mul(&vel, &dir, self->radius);
        v3_add(&p, &self->pos, &vel);
        if (rnd() % 100 < 10) {
            V3 t;

            v3_mul(&t, &dir, self->radius);
            v3_mul(&vel, &t, 0.5f);
            particle_add(D_006C4118, &self->pos, &vel, z);
        }
        if (self->radius < self->maxRadius)
            particle_add(D_006C4220, &p, &D_004D5838, z);
    }
}
