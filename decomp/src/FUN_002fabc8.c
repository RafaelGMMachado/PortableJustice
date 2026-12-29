/* Gira o objeto aos poucos na direcao dada. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;

extern s32 lib_fixunssfsi(f32);
extern short FUN_00142d70(f32, f32);
extern short FUN_001440e0(s32 a, s32 b, f32 t, f32 m0, f32 m1);

#define VTHIS(o, i) ((char *)(o) + (o)->vt[i].delta)

typedef s32 (*IntFn)(void *);
typedef Obj *(*ObjFn)(void *);
typedef void (*SetFn)(void *, s32);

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

static inline s32 heading(V3 *v)
{
    return FUN_00142d70(v->y, v->x);
}

void FUN_002fabc8(Obj *self, V3 *dir, f32 speed)
{
    V3 n = *dir;
    V3 t;
    V3 *d = &n;
    s32 from;
    s32 to;

    v3_norm(&t, d);
    from = ((IntFn)self->vt[3].fn)(VTHIS(self, 3));
    to = heading(d);
    {
        Obj *p = ((ObjFn)self->vt[36].fn)(VTHIS(self, 36));

        if (((IntFn)p->vt[6].fn)(VTHIS(p, 6)) & 1)
            speed = 0.1f;
    }
    from = FUN_001440e0(from, to, speed, -1.0f, -1.0f);
    ((SetFn)self->vt[4].fn)(VTHIS(self, 4), from);
}
