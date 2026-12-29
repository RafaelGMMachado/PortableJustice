#include "../include/function_names.h"
#include "../include/common.h"

/* Solta partículas em pontos da animação, saltando de 0 a 4 quadros por vez. */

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
} Self;

extern u32 D_003F7278;
extern char D_004D55D0[];

extern void *handle_target(s32 *);
extern s32 FUN_00180d48(void *);
extern void FUN_00180f88(void *, void *, V3 *, void *, s32, V3 *, f32 *, s32, f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 lib_fixunssfsi(f32);
extern s32 lib_rand(void);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_norm(V3 *out, V3 *v0)
{
    V3 *v = v0;
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

void EffectIceCube_v1(Self *self)
{
    s32 *h = &self->handle;
    s32 frame = 0;
    Obj *o = vobj(handle_target(h), 39);
    VEnt *e = &o->vt[11];
    s32 count;

    ((void (*)(void *, u32))e->fn)((char *)o + e->delta, 0x96FF6400);
    count = FUN_00180d48(vobj(vobj(handle_target(h), 39), 2));
    while (frame < count) {
        V3 v;
        V3 pos;
        V3 r;
        f32 height;
        void *a;
        void *b;
        void *d;

        v3_set(&v, 0.0f, 0.0f, 0.0f);
        a = vobj(vobj(handle_target(h), 39), 2);
        b = vobj(vobj(vobj(handle_target(h), 36), 8), 11);
        pos = *(V3 *)vobj(handle_target(h), 1);
        d = vobj(handle_target(h), 3);
        FUN_00180f88(a, b, &pos, d, frame, &v, &height, 0, vfloat(handle_target(h), 15));
        r.x = 2.0f * frand() - 1.0f;
        r.y = 2.0f * frand() - 1.0f;
        r.z = 2.0f * frand() - 1.0f;
        v3_norm(&pos, &r);
        particle_add(D_004D55D0, &v, &pos, 0.0f);
        frame += lib_rand() % 5;
    }
}
