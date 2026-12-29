/* Desenha os raios entre pontos do ator e do alvo, com desvio aleatorio. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct { void *p; } Handle;
typedef struct {
    struct VEnt *vt;
    s16 angle;
    u8 pad6[0x98 - 6];
    s32 on;
    u8 pad9C[4];
    Handle target;
} Self;

extern Obj *handle_target(Handle *);
extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s16);
extern V3 FUN_001894d0(void *, s32);
extern s32 FUN_002b21b0(Self *, s32);
extern f32 FUN_00188c88(Self *);
extern s32 lib_fixunssfsi(f32);
extern void FUN_0018c398(V3 *, V3 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void ModelEffectActor_v24(Self *);

typedef Obj *(*ObjFn)(void *);
typedef void (*SetFn)(void *, s32);

#define VCALL(T, o, i) (((T)(o)->vt[i].fn)((char *)(o) + (o)->vt[i].delta))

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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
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

static inline void v3_neg(V3 *r, V3 a)
{
    v3_set(r, -a.x, -a.y, -a.z);
}

static inline void v3_negp(V3 *r, V3 *a)
{
    v3_set(r, -a->x, -a->y, -a->z);
}

static inline void v3_mulv(V3 *r, V3 a, f32 s)
{
    v3_set(r, a.x * s, a.y * s, a.z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void KryptoLaserTrap_v24(Self *self)
{
    if (self->on) {
        Obj *o = VCALL(ObjFn, self, 39);

        ((SetFn)o->vt[11].fn)((char *)o + o->vt[11].delta, 0x3200);
        if (self->target.p) {
            V3 side;
            V3 a;
            V3 b;
            V3 p;
            V3 d;
            V3 c;
            s32 i;
            s32 j;

            v3_set(&side, FUN_00142c98(self->angle), FUN_00142d50(self->angle), 0.0f);
            for (i = 0; i < 5; i++) {
                a = FUN_001894d0(self, i);
                b = FUN_001894d0(handle_target(&self->target), FUN_002b21b0(self, i));
                for (j = 0; j < 25; j++) {
                    c = side;
                    v3_negp(&d, &c);
                    {
                        V3 m;
                        f32 k = 2.0f * FUN_00188c88(self);

                        v3_mulv(&m, side, k);
                        v3_add(&p, &d, &m);
                    }
                    p.z = 2.0f * FUN_00188c88(self) + -1.0f;
                    v3_norm(&d, &p);
                    v3_scale(&p, 0.75f);
                    v3_add(&d, &a, &p);
                    v3_add(&c, &b, &p);
                    FUN_0018c398(&d, &c, 0.0f, 0, 255, 0, 128, 0, 255, 0, 128);
                }
            }
        }
    }
    ModelEffectActor_v24(self);
}
