/* FUN_00130458: solta 10 particulas a um terco do caminho entre dois pontos do objeto, com velocidade
 * aleatoria voltada para o lado oposto ao alvo do handle (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VtEntry {
    s16 delta;
    s16 index;
    V3 *(*fn)(void *self);
};

typedef struct Obj {
    struct VtEntry *vtable;
} Obj;

typedef struct Self {
    s32 unk0;
    char handle[4];             /* 0x004 */
} Self;

extern u32 D_003F7278;
extern char D_004D5260[];

extern void *handle_target(void *handle);
extern void FUN_001894d0(V3 *out, void *obj, s32 which);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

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

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline f32 v3_dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void v3_neg(V3 *v)
{
    V3 t;

    v3_set(&t, -v->x, -v->y, -v->z);
    *v = t;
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

void FUN_00130458(Self *self, s32 side)
{
    V3 a;
    V3 b;
    V3 m;
    V3 t;
    V3 d;
    V3 n;
    V3 r;
    Obj *obj;
    struct VtEntry *e;
    s32 i;

    FUN_001894d0(&a, handle_target(self->handle), side != 1);
    FUN_001894d0(&b, handle_target(self->handle), side == 1 ? 4 : 5);
    v3_sub(&d, &b, &a);
    v3_mul(&t, &d, 0.33333331f);
    v3_add(&m, &a, &t);
    a = m;
    obj = handle_target(self->handle);
    e = &obj->vtable[1];
    v3_sub(&t, &a, e->fn((char *)obj + e->delta));
    v3_scale(&t, invsqrt(v3_dot(&t, &t)));
    m = t;
    m.z = 0.0f;
    for (i = 0; i < 10; i++) {
        r.x = 2.0f * frand() - 1.0f;
        r.y = 2.0f * frand() - 1.0f;
        r.z = 2.0f * frand() - 1.0f;
        v3_norm(&n, &r);
        v3_mul(&t, &n, 20.0f);
        if (v3_dot(&t, &m) < 0.0f) {
            v3_set(&n, -t.x, -t.y, -t.z);
            t = n;
        }
        particle_add(D_004D5260, &a, &t, 0.0f);
    }
}
