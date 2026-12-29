/* Efeito que segue o alvo tremendo: a cada 15 quadros sorteia um desvio lateral e, entre eles,
 * interpola a posicao. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct {
    u8 pad0[0x64];
    V3 pos;
} Node;
typedef struct {
    u8 pad0[0x4F8];
    V3 prev;
    V3 cur;
    u8 pad510[0x550 - 0x510];
    Node *node;
} Self;

extern s32 D_003F736C;

extern Obj *FUN_002ca6c8(Self *);
extern f32 FUN_00188c88(Self *);
extern s32 lib_fixunssfsi(f32);

typedef V3 *(*PosFn)(void *);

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

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_mulv(V3 *r, V3 a, f32 s)
{
    v3_set(r, a.x * s, a.y * s, a.z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_002f65c8(Self *self)
{
    s32 period = 15;
    s32 rem = D_003F736C % 15;
    f32 t = (f32)rem / (f32)period;
    V3 dir;
    V3 side;
    V3 off;

    if (rem == 0) {
        V3 *prev = &self->prev;
        V3 *cur = &self->cur;
        Obj *o;
        f32 amp;

        *prev = *cur;
        o = FUN_002ca6c8(self);
        *cur = *VCALL(PosFn, o, 1);
        amp = (2.0f * FUN_00188c88(self) - 1.0f) * 36.0f;
        v3_set(&dir, cur->x - prev->x, cur->y - prev->y, 0.0f);
        if (dir.x * dir.x + dir.y * dir.y == 0.0f) {
            v3_set(&side, 1.0f, 0.0f, 0.0f);
            dir = side;
        }
        v3_norm(&side, &dir);
        v3_set(&side, dir.y, -dir.x, 0.0f);
        v3_mul(&off, &side, amp);
        self->cur.x += off.x;
        cur->y += off.y;
        cur->z += off.z;
    }
    v3_mulv(&side, self->cur, t);
    {
        V3 b;

        v3_mulv(&b, self->prev, 1.0f - t);
        v3_add(&dir, &side, &b);
    }
    self->node->pos = dir;
}
