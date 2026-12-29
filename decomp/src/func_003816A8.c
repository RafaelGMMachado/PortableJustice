/* func_003816A8: amostra uma curva de Bezier cubica em n pontos.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Sample {
    V3 pos;         /* 0x00 */
    char _0C[4];
    V3 prev;        /* 0x10 */
    char _1C[0x30 - 0x1C];
} Sample;

typedef struct Curve {
    char _000[0x360];
    V3 p0;          /* 0x360 */
    V3 p1;          /* 0x36C */
    V3 p2;          /* 0x378 */
    V3 p3;          /* 0x384 */
    char _390[0xC];
    Sample *out;    /* 0x39C */
    char _3A0[8];
    u32 n;          /* 0x3A8 */
    u32 m;          /* 0x3AC */
    char _3B0[8];
    f32 drop;       /* 0x3B8 */
} Curve;

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_mul(V3 *r, const V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

/* provavel operator*(f32, const V3 &) do C++: z e y saem em outra ordem */
static inline void v3_smul(V3 *r, const V3 *a, f32 s)
{
    f32 z = a->z * s;
    f32 y = a->y * s;
    v3_set(r, a->x * s, y, z);
}

void Cloth_Load_v3(Curve *c)
{
    f32 dt = 1.0f / ((f32) c->n - 1.0f);
    f32 t = 0.0f;
    u32 i;

    for (i = 0; i < c->n; i++) {
        V3 r, s2, s1, a, b, d, e;
        f32 u = 1.0f - t;
        f32 u2 = u * u;
        f32 t2 = t * t;
        f32 ut = u * t;
        v3_mul(&a, &c->p0, u2 * u);
        v3_mul(&b, &c->p1, u2 * t * 3.0f);
        v3_add(&s1, &a, &b);
        v3_mul(&d, &c->p2, ut * t * 3.0f);
        v3_add(&s2, &s1, &d);
        v3_smul(&e, &c->p3, t2 * t);
        v3_add(&r, &s2, &e);
        c->out[i].pos = r;
        c->out[i].prev = c->out[i].pos;
        t += dt;
    }
    c->out[(c->m - 1) * c->n].pos = c->p0;
    c->out[(c->m - 1) * c->n].pos.z -= c->drop * (f32)c->m;
    c->out[(c->m - 1) * c->n].prev = c->out[(c->m - 1) * c->n].pos;
    c->out[c->m * c->n - 1].pos = c->p3;
    c->out[c->m * c->n - 1].pos.z -= c->drop * (f32)c->m;
    c->out[c->m * c->n - 1].prev = c->out[c->m * c->n - 1].pos;
}
