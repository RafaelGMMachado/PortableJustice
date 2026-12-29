/* Construtor do efeito de arco preso a um objeto: calcula as duas pontas e cria o raio. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { f32 m[12]; } Mat;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { s32 w[1]; } Handle;
typedef struct Self {
    s32 f0;
    Handle h;
    const void *vt;
    s32 a;
    s32 b;
    s32 f14;
    s32 f18;
    void *beam;
    f32 f20;
} Self;

extern const char D_003B4E70[];

extern void Effect_construct(Self *, Obj *);
extern void *FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);
extern void FUN_0018e058(void *, V3 *, V3 *, f32);
extern void *handle_target(void *);
extern void FUN_0017e2c0(Obj *, V3 *, void *, void *, s32, V3 *, s32, f32);
extern void lib_memset(void *, s32, s32);
extern void FUN_00142640(V3 *, Mat *, V3 *);

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vbool(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline V3 *vpos(Obj *o)
{
    VEnt *e = &o->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void vmtx(Obj *o, Mat *m)
{
    VEnt *e = &o->vt[12];

    ((void (*)(void *, Mat *))e->fn)((char *)o + e->delta, m);
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3zero(V3 *v)
{
    v3set(v, 0.0f, 0.0f, 0.0f);
}

static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void mzero(Mat *m)
{
    lib_memset(m, 0, sizeof(Mat));
}

static inline Obj *target(void *h)
{
    return handle_target(h);
}

Self *EffectSwoosh_construct(Self *self, Obj *owner, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 i, s32 j,
                   f32 x, f32 y, f32 z)
{
    V3 p1, p2;
    V3 tmp;
    f32 one;

    Effect_construct(self, owner);
    self->a = a;
    self->b = b;
    self->f14 = 0;
    self->vt = D_003B4E70;
    self->f18 = c;
    self->f20 = y;
    self->beam = FUN_0018de00(d, e, x, 2, f, g, i, j);
    v3zero(&p1);
    v3zero(&p2);
    if (!vbool(vget(owner, 38), 10)) {
        one = 1.0f;
        {
            Obj *o = vget(vget(target(&self->h), 39), 2);
            Obj *t;
            Obj *m;

            tmp = *vpos(target(&self->h));
            t = vget(target(&self->h), 3);
            m = vget(vget(vget(target(&self->h), 36), 8), 11);

            FUN_0017e2c0(o, &tmp, t, m, self->a, &p1, 0, one);
        }
        {
            Obj *o = vget(vget(target(&self->h), 39), 2);
            Obj *t;
            Obj *m;

            tmp = *vpos(target(&self->h));
            t = vget(target(&self->h), 3);
            m = vget(vget(vget(target(&self->h), 36), 8), 11);

            FUN_0017e2c0(o, &tmp, t, m, self->b, &p2, 0, one);
        }
    } else {
        one = 1.0f;
        {
            Obj *o = vget(vget(target(&self->h), 39), 2);

            v3zero(&tmp);
            FUN_0017e2c0(o, &tmp, 0, 0, self->a, &p1, 0, one);
            o = vget(vget(target(&self->h), 39), 2);
            v3zero(&tmp);
            FUN_0017e2c0(o, &tmp, 0, 0, self->b, &p2, 0, one);
        }
        {
            Mat m;
            Obj *q;

            mzero(&m);
            q = vget(vget(target(&self->h), 38), 6);
            {
                Obj *o = vget(target(q), 37);
                Mat *mp = &m;

                vmtx(o, mp);
                FUN_00142640(&p1, mp, &p1);
                FUN_00142640(&p2, mp, &p2);
            }
            {
                V3 part;
                V3 diff;

                v3sub(&diff, &p1, &p2);
                v3scale(&part, &diff, 0.4f);
                v3add(&tmp, &p2, &part);
                p1 = tmp;
            }
        }
    }
    FUN_0018e058(self->beam, &p1, &p2, z);
    return self;
}
