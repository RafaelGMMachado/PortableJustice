/* FUN_00114468: colisão de um pano (grade w x h de pontos) com os cones de um personagem: monta os cones no espaço do
 * pano e empurra para fora cada ponto que estiver dentro. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { f32 m[12]; } Mat;
struct Bone { V3 a; f32 ra; V3 b; f32 rb; V3 n; f32 p2C; };
struct Cap { V3 a; V3 d; V3 n; V3 u; V3 v; V3 lo; V3 hi; f32 p54[12]; };
struct Pt { V3 p; f32 pC; V3 old; f32 p1C[5]; };
struct Self {
    struct Bone bone[16];   /* 0x000 */
    Mat m;                  /* 0x300 */
    char p330[0x6C];
    struct Pt *pt;          /* 0x39C */
    char p3A0[8];
    s32 w, h;               /* 0x3A8 */
    u32 n;                  /* 0x3B0 */
};

extern void FUN_00142640(V3 *, Mat *, V3 *);
extern void FUN_00142708(Mat *, Mat *);
extern s32 lib_fixunssfsi(f32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_003811f0(struct Cap *);
extern f32 sqrtf(f32);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
#ifdef __mips__
static inline f32 fmin2(f32 a, f32 b) { f32 r; asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
#else
static inline f32 fmin2(f32 a, f32 b) { f32 r; r = b < a ? b : a; return r; }
#endif
#ifdef __mips__
static inline f32 fmax2(f32 a, f32 b) { f32 r; asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
#else
static inline f32 fmax2(f32 a, f32 b) { f32 r; r = a < b ? b : a; return r; }
#endif
static inline void mzero(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }
static inline void v3zero(V3 *v) { v3set(v, 0.0f, 0.0f, 0.0f); }
static inline void v3splat(V3 *v, f32 k) { v3set(v, k, k, k); }
static inline f32 dot3(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline void v3mul(V3 *a, f32 k) { a->x *= k; a->y *= k; a->z *= k; }
static inline void v3inc(V3 *a, V3 *b) { a->x += b->x; a->y += b->y; a->z += b->z; }
static inline void v3min(V3 *r, V3 *a, V3 *b) { v3set(r, fmin2(a->x, b->x), fmin2(a->y, b->y), fmin2(a->z, b->z)); }
static inline void v3max(V3 *r, V3 *a, V3 *b) { v3set(r, fmax2(a->x, b->x), fmax2(a->y, b->y), fmax2(a->z, b->z)); }
static inline void cross(V3 *r, V3 *a, V3 *b)
{
    v3zero(r);
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}
static inline s32 inbox(V3 *lo, V3 *hi, V3 *p)
{
    s32 r = 0;

    if (p->x >= lo->x && p->x <= hi->x && p->y >= lo->y && p->y <= hi->y && p->z >= lo->z && p->z <= hi->z)
        r = 1;
    return r;
}
static inline struct Bone *at(struct Bone *t, u32 i) { struct Bone *p = t; p += i; return p; }
static inline f32 id(f32 a) { return a; }
static inline f32 lerp2(struct Bone *b, f32 t) { f32 a = b->ra; f32 d = b->rb; d -= a; d = t * id(d); return a + d; }

static inline void norm(V3 *p) { v3scale(p, p, rsqrt_approx(p->x * p->x + p->y * p->y + p->z * p->z)); }
static inline V3 *normp(V3 *p) { norm(p); return p; }

void FUN_00114468(struct Self *self)
{
    struct {
        struct Cap cap[16];
        Mat m;
        V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; V3 d; f32 p3; V3 e; f32 p4; V3 f; f32 p5; V3 g; f32 p6; V3 h; f32 p7;
        V3 i;
        f32 p8;
    } l;
    u32 n, j, i;

    {
        struct Cap *c = l.cap;
        s32 k;

        for (k = 15; k != -1; k--) {
            FUN_003811f0(c);
            c++;
        }
    }
    mzero(&l.m);
    FUN_00142708(&l.m, &self->m);
    for (n = 0; n < self->n; n++) {
        struct Bone *b;

        v3zero(&l.a);
        v3zero(&l.b);
        FUN_00142640(&l.a, &l.m, &self->bone[n].a);
        FUN_00142640(&l.b, &l.m, &self->bone[n].b);
        l.c = *normp(&self->bone[n].n);
        b = &self->bone[n];
        l.cap[n].a = l.a;
        v3sub(&l.d, &l.b, &l.a);
        l.cap[n].d = l.d;
        l.cap[n].n = l.c;
        cross(&l.e, &l.cap[n].d, &l.c);
        l.cap[n].u = l.e;
        cross(&l.d, &l.c, &l.cap[n].u);
        l.cap[n].v = l.d;
        v3mul(&l.cap[n].v, 1.0f / dot3(&l.cap[n].u, &l.cap[n].u));

        v3splat(&l.i, b->ra);
        v3sub(&l.d, &l.a, &l.i);
        v3add(&l.f, &l.a, &l.i);
        v3splat(&l.i, b->rb);
        v3sub(&l.g, &l.b, &l.i);
        v3add(&l.h, &l.b, &l.i);
        v3min(&l.i, &l.d, &l.g);
        l.cap[n].lo = l.i;
        v3max(&l.i, &l.f, &l.h);
        l.cap[n].hi = l.i;
    }
    for (j = 0; j < self->w * self->h; j++) {
        for (i = 0; i < self->n; i++) {
            if (inbox(&l.cap[i].lo, &l.cap[i].hi, &self->pt[j].p)) {
                f32 r, d2;

                v3sub(&l.a, &self->pt[j].p, &l.cap[i].a);
                {
                    f32 v = dot3(&l.cap[i].v, &l.a);
                    f32 q;
                    if (v < 0.0f)
                        q = 0.0f;
                    else if (1.0f < v)
                        q = 1.0f;
                    else
                        q = v;
                    {
                        f32 t;
#ifdef __mips__
                        asm("" : "=f"(t) : "0"(q)); /* cópia do resultado do clamp */
#else
                        t = q;
#endif
                        r = lerp2(at(self->bone, i), t);
                        r *= r;
                        v3scale(&l.c, &l.cap[i].d, t);
                        v3add(&l.b, &l.cap[i].a, &l.c);
                    }
                }
                v3sub(&l.c, &l.b, &self->pt[j].p);
                d2 = dot3(&l.c, &l.c);
                if (d2 < r) {
                    f32 s0 = dot3(&l.c, &l.cap[i].n), s;

                    s = (s0 + sqrtf(r - (d2 - s0 * s0))) * 0.5f;
                    l.e = l.cap[i].n;
                    v3scale(&l.d, &l.e, s);
                    v3inc(&self->pt[j].p, &l.d);
                    v3sub(&l.e, &self->pt[j].p, &self->pt[j].old);
                    v3scale(&l.d, &l.e, 0.5f);
                    v3inc(&self->pt[j].old, &l.d);
                }
            }
        }
    }
}
