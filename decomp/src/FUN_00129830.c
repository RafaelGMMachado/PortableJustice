#include "../include/function_names.h"
#include "../include/common.h"

/* Efeito preso a uma animação: avança o quadro e emite partículas conforme o estado. */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    char pad00[4];
    s32 handle;          /* 0x04 */
    char pad08[4];
    s32 first;           /* 0x0C */
    s32 last;            /* 0x10 */
    s32 frame;           /* 0x14 */
    s32 tick;            /* 0x18 */
    s32 state;           /* 0x1C */
} Self;

extern V3 D_004D5838;
extern char D_004D4E40[];
extern char D_004D4E98[];

extern void *handle_target(s32 *);
extern void FUN_00180f88(void *, void *, V3 *, void *, s32, V3 *, s32, s32, f32);
extern void FUN_00259670(void *, s32, V3 *);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline f32 vfloat(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

s32 EffectRunThruData_v2(Self *self)
{
    V3 v;
    V3 pos;
    V3 p1;
    V3 diff;
    V3 res;
    V3 step;

    if (self->state == 0) {
        if (++self->tick >= 2) {
            void *a;
            void *b;
            void *d;

            self->tick = 0;
            if (++self->frame >= self->last) {
                self->frame = self->first;
            }
            v3_set(&v, 0.0f, 0.0f, 0.0f);
            a = vobj(vobj(handle_target(&self->handle), 39), 2);
            b = vobj(vobj(vobj(handle_target(&self->handle), 36), 8), 11);
            pos = *(V3 *)vobj(handle_target(&self->handle), 1);
            d = vobj(handle_target(&self->handle), 3);
            FUN_00180f88(a, b, &pos, d, self->frame, &v, 0, 0,
                         vfloat(handle_target(&self->handle), 15));
            particle_add(D_004D4E40, &v, &D_004D5838, 0.0f);
        }
    } else if (self->state == 1) {
        if (++self->tick >= 4) {
            Obj *o;
            VEnt *e;

            self->tick = 0;
            if (++self->frame >= self->last) {
                self->frame = self->first;
            }
            o = vobj(handle_target(&self->handle), 39);
            e = &o->vt[9];
            ((void (*)(void *, s32))e->fn)((char *)o + e->delta, 1 << self->frame);
        }
    } else if (self->state == 2) {
        f32 t;

        if (++self->tick >= 18) {
            self->tick = 0;
            if (++self->frame >= self->last - 1) {
                self->frame = self->first;
            }
        }
        t = (f32)self->tick / 18.0f;
        v3_set(&v, 0.0f, 0.0f, 0.0f);
        v3_set(&p1, 0.0f, 0.0f, 0.0f);
        FUN_00259670(handle_target(&self->handle), self->frame, &v);
        FUN_00259670(handle_target(&self->handle), self->frame + 1, &p1);
        v3_sub(&diff, &p1, &v);
        v3_mul(&step, &diff, t);
        v3_add(&res, &v, &step);
        particle_add(D_004D4E98, &res, &D_004D5838, 0.0f);
    }
    return 1;
}
