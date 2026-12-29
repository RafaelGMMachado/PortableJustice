#include "../include/function_names.h"
#include "../include/common.h"

/* Emissor de rastro: por até 100 quadros, solta 15 pares de partículas entre pontos da animação. */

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
    VEnt *vt;            /* 0x08 */
    s32 frames;          /* 0x0C */
} Self;

typedef struct Actor {
    VEnt *vt;
    char pad04[0x3C];
    u64 flags;           /* 0x40 */
} Actor;

extern u32 D_003F7278;
extern char D_004D5418[];
extern char D_004D5470[];

extern void *handle_target(s32 *);
extern s32 FUN_00180d48(void *);
extern void FUN_00180f88(void *, void *, V3 *, void *, s32, V3 *, f32 *, void *, f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 lib_fixunssfsi(f32);
extern s32 actor_get_flags(void *);
extern void FUN_00258c58(void *);
extern void FUN_00182110(void *);
extern void FUN_00181e88(void *);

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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *out, V3 *a, V3 *b)
{
    v3_set(out, a->x - b->x, a->y - b->y, a->z - b->z);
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

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline u8 tipo(Actor *o)
{
    return o->flags >> 50;
}

s32 EffectFadeActor_v2(Self *self)
{
    Actor *o = handle_target(&self->handle);

    if (++self->frames < 0x80) {
        Obj *t = vobj(o, 39);
        VEnt *e = &t->vt[11];

        ((void (*)(void *, u32))e->fn)((char *)t + e->delta, self->frames << 25);
        if (self->frames < 100) {
            s32 count = FUN_00180d48(vobj(vobj(o, 39), 2));

            if (count > 0) {
                s32 i;

                for (i = 0; i < 15; i++) {
                    V3 p0;
                    V3 p1;
                    V3 pos;
                    V3 dir;
                    void *a;
                    void *b;
                    void *d;
                    s32 f0;
                    s32 f1;

                    v3_set(&p0, 0.0f, 0.0f, 0.0f);
                    v3_set(&p1, 0.0f, 0.0f, 0.0f);
                    f0 = (s32)rnd() % count;
                    f1 = (s32)rnd() % count;
                    a = vobj(vobj(o, 39), 2);
                    b = vobj(vobj(vobj(o, 36), 8), 11);
                    pos = *(V3 *)vobj(o, 1);
                    d = vobj(o, 3);
                    FUN_00180f88(a, b, &pos, d, f0, &p0, 0, 0, vfloat(o, 15));
                    a = vobj(vobj(o, 39), 2);
                    b = vobj(vobj(vobj(o, 36), 8), 11);
                    pos = *(V3 *)vobj(o, 1);
                    d = vobj(o, 3);
                    FUN_00180f88(a, b, &pos, d, f1, &p1, 0, 0, vfloat(o, 15));
                    v3_sub(&pos, &p1, &p0);
                    v3_norm(&dir, &pos);
                    pos.x *= 10.0f;
                    pos.y *= 10.0f;
                    pos.z *= 10.0f;
                    particle_add(D_004D5418, &p0, &pos, 0.0f);
                    particle_add(D_004D5470, &p0, &pos, 0.0f);
                }
            }
        }
        if (self->frames < 0x80 && (actor_get_flags(o) & 0x10) && !(actor_get_flags(o) & 0x200000)) {
            goto fim;
        }
    }
    FUN_00258c58(o);
    if ((tipo(o) & 0x3F) != 0x3F) {
        FUN_00182110(o);
    } else if (!(actor_get_flags(o) & 0x80)) {
        FUN_00181e88(o);
    }
    if (self != 0) {
        VEnt *e = &self->vt[21];

        ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
    }
fim:
    return 1;
}
