/* FUN_00129490: EffectSimpleShockwave, atualizacao: a cada `period` quadros emite um anel de
 * particulas e cresce (ou encolhe) o raio; no fim solta um anel mais rapido. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct V3 { f32 x, y, z; } V3;

/* EffectSimpleShockwave */
typedef struct Self {
    s32 f00;
    s32 actor;           /* 0x04 */
    VEnt *vt;            /* 0x08 */
    V3 pos;              /* 0x0C */
    f32 max;             /* 0x18 */
    f32 radius;          /* 0x1C */
    f32 speed;           /* 0x20 */
    s32 step;            /* 0x24 */
    s32 period;          /* 0x28 */
    void *emitter;       /* 0x2C */
    s32 tick;            /* 0x30 */
    s32 inward;          /* 0x34 */
} Self;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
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

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* destrutor virtual (vptr em +8) com 3 */
static inline void self_kill(Self *self)
{
    VEnt *e = &self->vt[21];

    ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
}

static inline void self_delete(Self *self)
{
    if (self)
        self_kill(self);
}

s32 EffectSimpleShockwave_v2(Self *self)
{
    V3 dir;
    V3 p;
    V3 t1;
    V3 t2;
    s32 i;

    if (++self->tick < self->period)
        return 0;
    self->tick = 0;
    for (i = 0; i < 0xFFFE; i += self->step) {
        f32 c = FUN_00142c98(i);

        v3_set(&dir, c, FUN_00142d50(i), 0.0f);
        v3_mul(&t1, &dir, self->radius);
        v3_add(&p, &self->pos, &t1);
        particle_add(self->emitter, &p, &dir, 0.0f);
    }
    if (self->inward) {
        self->radius -= self->speed;
        if (self->radius <= 0.0f) {
            if (self) {
                self_kill(self);
                return 1;
            }
        }
    } else {
        self->radius += self->speed;
        if (self->radius > self->max) {
            f32 fast = self->speed * 2.0f;
            f32 r = self->radius - self->speed * 3.0f;

            for (i = 0; i < 0xFFFE; i += self->step) {
                f32 c = FUN_00142c98(i);

                v3_set(&dir, c, FUN_00142d50(i), 0.0f);
                v3_mul(&t2, &dir, r);
                v3_add(&p, &self->pos, &t2);
                v3_scale(&dir, fast);
                particle_add(self->emitter, &p, &dir, 0.0f);
            }
            self_delete(self);
        }
    }
    return 1;
}
