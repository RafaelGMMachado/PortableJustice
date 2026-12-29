/* FUN_00122680: calcula dois pontos presos a ossos de um personagem e desenha
 * o efeito entre eles (hipotese: rastro de arma). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Mtx {
    f32 m[12];
} Mtx;

typedef struct Self {
    char p0[4];
    s32 handle;          /* 0x04 */
    char p8[4];
    s32 bone0;           /* 0x0C */
    s32 bone1;           /* 0x10 */
    char p14[8];
    s32 fx;              /* 0x1C */
    f32 arg;             /* 0x20 */
} Self;

extern void *handle_target(void *);
extern void FUN_0017e2c0(void *, V3 *, void *, void *, s32, V3 *, s32, f32);
extern void lib_memset(void *, s32, s32);
extern void FUN_00142640(V3 *, Mtx *, V3 *);
extern void FUN_0018e058(s32, V3 *, V3 *, f32);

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

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void mtx_clear(Mtx *m)
{
    lib_memset(m, 0, sizeof(Mtx));
}

void EffectSwoosh_v1(Self *self)
{
    s32 *h = &self->handle;
    V3 p0;
    V3 p1;
    V3 tmp;

    v3_set(&p0, 0.0f, 0.0f, 0.0f);
    v3_set(&p1, 0.0f, 0.0f, 0.0f);
    {
        void *a = vobj(vobj(handle_target(h), 39), 2);
        void *b;
        void *c;

        tmp = *(V3 *)vobj(handle_target(h), 1);
        b = vobj(handle_target(h), 3);
        c = vobj(vobj(vobj(handle_target(h), 36), 8), 11);
        FUN_0017e2c0(a, &tmp, b, c, self->bone0, &p0, 0, 1.0f);
    }
    {
        void *a = vobj(vobj(handle_target(h), 39), 2);
        void *b;
        void *c;

        tmp = *(V3 *)vobj(handle_target(h), 1);
        b = vobj(handle_target(h), 3);
        c = vobj(vobj(vobj(handle_target(h), 36), 8), 11);
        FUN_0017e2c0(a, &tmp, b, c, self->bone1, &p1, 0, 1.0f);
    }
    if (!vobj(vobj(handle_target(h), 38), 10)) {
        {
            void *a = vobj(vobj(handle_target(h), 39), 2);
            void *b;
            void *c;

            tmp = *(V3 *)vobj(handle_target(h), 1);
            b = vobj(handle_target(h), 3);
            c = vobj(vobj(vobj(handle_target(h), 36), 8), 11);
            FUN_0017e2c0(a, &tmp, b, c, self->bone0, &p0, 0, 1.0f);
        }
        {
            void *a = vobj(vobj(handle_target(h), 39), 2);
            void *b;
            void *c;

            tmp = *(V3 *)vobj(handle_target(h), 1);
            b = vobj(handle_target(h), 3);
            c = vobj(vobj(vobj(handle_target(h), 36), 8), 11);
            FUN_0017e2c0(a, &tmp, b, c, self->bone1, &p1, 0, 1.0f);
        }
    } else {
        {
            void *a = vobj(vobj(handle_target(h), 39), 2);

            v3_set(&tmp, 0.0f, 0.0f, 0.0f);
            FUN_0017e2c0(a, &tmp, 0, 0, self->bone0, &p0, 0, 1.0f);
        }
        {
            void *a = vobj(vobj(handle_target(h), 39), 2);

            v3_set(&tmp, 0.0f, 0.0f, 0.0f);
            FUN_0017e2c0(a, &tmp, 0, 0, self->bone1, &p1, 0, 1.0f);
        }
        {
            Mtx m;
            V3 e;
            V3 d;
            Obj *o;
            VEnt *fn;

            mtx_clear(&m);
            o = vobj(handle_target(vobj(vobj(handle_target(h), 38), 6)), 37);
            fn = &o->vt[12];
            ((void (*)(void *, Mtx *))fn->fn)((char *)o + fn->delta, &m);
            FUN_00142640(&p0, &m, &p0);
            FUN_00142640(&p1, &m, &p1);
            v3_sub(&d, &p0, &p1);
            v3_mul(&e, &d, 0.4f);
            v3_add(&tmp, &p1, &e);
            p0 = tmp;
        }
    }
    FUN_0018e058(self->fx, &p0, &p1, self->arg);
}
