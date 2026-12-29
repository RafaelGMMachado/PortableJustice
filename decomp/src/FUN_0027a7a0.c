/* FUN_0027a7a0: atualiza o objeto, prepara as particulas uma vez e as solta em intervalos.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F736C, 4");
asm(".extern D_003F9797, 1");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Self {
    VE *vt;             /* 0x000 */
    char p4[0xA4];
    s8 mode;            /* 0x0A8 */
    char pA9[3];
    void *emitter;      /* 0x0AC */
} Self;

typedef s32 (*IdFn)(void *);
typedef V3 *(*PosFn)(void *);
typedef void (*SndFn)(void *, s16);

extern s32 D_003F736C;
extern s8 D_003F9797;
extern char D_006C7A60[];
extern char D_006C7AB8[];
extern char D_006C7B10[];

extern void ActionProp_v23(Self *);
extern void FUN_0018b530(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
extern V3 FUN_00188d68(Self *);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void PowerUpProp_v23(Self *self)
{
    f32 height;
    f32 spread;
    s32 period;
    V3 vel;

    ActionProp_v23(self);
    {
        VE *e = &self->vt[4];
        void *o = (char *)self + e->d;

        ((SndFn)e->f)(o, ((IdFn)self->vt[3].f)((char *)self + self->vt[3].d) + 0x960);
    }
    if (D_003F9797) {
        FUN_0018b530(D_006C7A60, 0x80, 0x4B, 0, 0x82, 0x46, 0, 0, 16.523998f, 0.634998f, 0.225f, 6, 2, 1, 6, 0);
        FUN_0018b530(D_006C7AB8, 0, 0x52, 0x80, 0x6E, 0x0B, 0x1F, 0x80, 16.644999f, 0.634998f, 0.22f, 6, 2, 1, 6, 0);
        FUN_0018b530(D_006C7B10, 0xAA, 0x3B, 0xF7, 0x6D, 0x29, 2, 0x66, 16.222998f, 0.346999f, 0.23f, 6, 2, 1, 6, 0);
        D_003F9797 = 0;
    }
    height = 0.0f; spread = height; period = 1;
    if (self->mode == 0 || self->mode == period || self->mode == 2) {
        period = -4; asm("" : "=r"(period) : "0"(period)); height = 16.0f;asm("" : "=f"(height) : "0"(height));
    }
    if (!period || D_003F736C % period == 0) {
        V3 pos;
        f32 zero;
        V3 off;
        V3 *p;

zero = 0.0f; pos = FUN_00188d68(self);
        vel.x = pos.x * spread;
        vel.y = pos.y * spread;
        vel.z = pos.z * spread;
        asm("" : "=f"(zero) : "0"(zero));if (vel.z < zero)
            vel.z = -vel.z;
        p = ((PosFn)self->vt[1].f)((char *)self + self->vt[1].d);
        {
            V3 dir = FUN_00188d68(self);

v3_mul(&off, &dir, height);
        }
        v3_add(&pos, p, &off);
        particle_add(self->emitter, &pos, &vel, zero);
    }
}
