#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mtx34 { f32 m[12]; } Mtx34;
struct Rng { u32 seed; };

typedef struct Impacto {
    u8 _0[0x14];
    s32 nivel;      /* 0x14 */
    u8 som[0x30];   /* 0x18 */
    V3 pos;         /* 0x48 */
} Impacto;

extern struct Rng D_003F7278;
extern s32 D_003F736C;
extern char D_006C9E10[];
extern char D_006C9DB8[];
extern V3 D_004D5838;
extern s32 lib_fixunssfsi(f32);
extern void lib_memset(void *, s32, s32);
extern void FUN_00143180(Mtx34 *, V3 *, V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001427d0(V3 *, Mtx34 *, V3 *);
extern void particle_add(char *who, V3 *pos, V3 *vel, f32 age);
extern void FUN_00173298(void *);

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

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline f32 randf(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * 0.0000152587890625f;
}

/* Anel de quatro jatos girados para a direcao n. */
static inline void anel(const V3 *pos, V3 *n, V3 *p)
{
    Mtx34 m;
    Mtx34 *pm;
    V3 *pp;
    V3 q;
    V3 vel;
    s32 i;
    s32 k;

    k = 0;
    lib_memset(&m, 0, sizeof(m));
    pm = &m;
    pp = p;
    *p = *pos;
    FUN_00143180(pm, pp, n, 1.0f);
    for (i = 3; i >= 0; i--) {
        s32 ang = D_003F736C * 0x320 + k;
        f32 c = FUN_00142c98(ang);
        f32 s = FUN_00142d50(ang);
        f32 idade;

        k += 0x3FFF;
        v3_set(p, c * 12.0f, 0.0f, s * 12.0f);
        idade = p->y;
        FUN_001427d0(pp, pm, pp);
        v3_set(&q, pos->x + p->x, pos->y + p->y, pos->z + p->z);
        v3_set(&vel, pos->x - q.x, pos->y - q.y, pos->z - q.z);
        particle_add(D_006C9E10, &q, &vel, idade);
    }
}

/* Cinco faiscas em direcoes aleatorias, a partir de um ponto a frente de pos. */
static inline void faiscas(const V3 *pos, V3 *n, V3 *p)
{
    V3 q;
    V3 vel;
    V3 desvio;
    V3 r;
    V3 *pr;
    s32 i;

    v3_set(&q, n->x * 5.0f, n->y * 5.0f, n->z * 5.0f);
    v3_set(p, pos->x + q.x, pos->y + q.y, pos->z + q.z);
    for (i = 0; i < 5; i++) {
        f32 x = randf() * 2.0f - 1.0f;
        f32 y = randf() * 2.0f - 1.0f;
        f32 z = randf() * 2.0f - 1.0f;
        f32 s;

        v3_set(&r, x, y, z);
        pr = &r;
        s = invsqrt(r.x * r.x + r.y * r.y + r.z * r.z);
        v3_scale(pr, s);
        desvio = *pr;
        v3_set(&vel, desvio.x * 1.5f, desvio.y * 1.5f, desvio.z * 1.5f);
        v3_set(&q, p->x + vel.x, p->y + vel.y, p->z + vel.z);
        particle_add(D_006C9DB8, &q, &D_004D5838, 0.0f);
    }
}

/* Efeito de impacto em pos, na direcao dir: a partir do nivel 4, um anel de
 * quatro jatos; sempre cinco faiscas aleatorias. */
void PlasmaBoltEffect_v3(Impacto *self, const V3 *pos, const V3 *dir)
{
    V3 n = *dir;
    V3 p;

    v3_norm(&p, &n);
    if (self->nivel >= 4) {
        anel(pos, &n, &p);
    }
    faiscas(pos, &n, &p);
    self->pos = *pos;
    FUN_00173298(self->som);
}
