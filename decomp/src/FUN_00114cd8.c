/* Normais, deslocamento pelo vento e posicoes empacotadas de cada ponto do pano. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct Pt { V3 p; char pC[0x1C - 0xC]; s16 q[3]; s8 n[3]; char p25[0x30 - 0x25]; };
struct Self {
    char p0[0x390];
    V3 wind;                /* 0x390 */
    struct Pt *pt;          /* 0x39C */
    char p3A0[8];
    u32 w, h;               /* 0x3A8 */
};

extern s32 lib_fixunssfsi(f32);
extern f32 fabsf(f32);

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

static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3cross(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

static inline void v3mul(V3 *a, f32 k)
{
    a->x *= k;
    a->y *= k;
    a->z *= k;
}

static inline f32 v3dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3inc(V3 *a, V3 *b) { a->x += b->x; a->y += b->y; a->z += b->z; }
static inline V3 normal(V3 *u, V3 *l, V3 *r, V3 *d)
{
    V3 n, s2, s1, c1, c2, c3, c4;

    v3cross(&c1, d, r);
    v3cross(&c2, l, d);
    v3add(&s1, &c1, &c2);
    v3cross(&c3, u, l);
    v3add(&s2, &s1, &c3);
    v3cross(&c4, r, u);
    v3add(&n, &s2, &c4);
    v3mul(&n, rsqrt_approx(n.x * n.x + n.y * n.y + n.z * n.z));
    return n;
}

static inline void pack_normal(struct Self *self, s32 i, V3 *n)
{
    self->pt[i].n[0] = n->x * 127.0f;
    self->pt[i].n[1] = n->y * 127.0f;
    self->pt[i].n[2] = n->z * 127.0f;
}

void FUN_00114cd8(struct Self *self)
{
    u32 y, x;

    for (y = 0; y < self->h; y++) {
        for (x = 0; x < self->w; x++) {
            s32 i = y * self->w + x;
            s32 up = i - self->w;
            s32 left = i - 1;
            s32 right = i + 1;
            s32 down = i + self->w;
            V3 u, l, r, d;
            V3 nn;

            if (y == 0)
                v3zero(&u);
            else
                v3sub(&u, &self->pt[up].p, &self->pt[i].p);
            if (x == 0)
                v3zero(&l);
            else
                v3sub(&l, &self->pt[left].p, &self->pt[i].p);
            if (x == self->w - 1)
                v3zero(&r);
            else
                v3sub(&r, &self->pt[right].p, &self->pt[i].p);
            if (y == self->h - 1)
                v3zero(&d);
            else
                v3sub(&d, &self->pt[down].p, &self->pt[i].p);
            nn = normal(&u, &l, &r, &d);
            pack_normal(self, i, &nn);
            {
                V3 push;
                f32 k = fabsf(v3dot(&nn, &self->wind));

                v3scale(&push, &self->wind, k);
                v3inc(&self->pt[i].p, &push);
            }
            self->pt[i].q[0] = self->pt[i].p.x * 16.0f;
            self->pt[i].q[1] = self->pt[i].p.y * 16.0f;
            self->pt[i].q[2] = self->pt[i].p.z * 16.0f;
        }
    }
}
