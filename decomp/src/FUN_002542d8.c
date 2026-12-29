/* FUN_002542d8: testa se o golpe `src` acerta o ator: caixa do dono, cilindro, círculo no ponto do golpe ou
 * raio com o cenário, conforme o tipo do golpe. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Circle { V2 c; f32 r; } Circle;
typedef struct Box { V2 c; V2 half; V2 ax; V2 ay; f32 r; } Box;

typedef struct Node { char p0[0xC]; void *o; } Node;
typedef struct Handle { Node *n; } Handle;

typedef struct Actor {
    char *vt;               /* 0x00 */
    char p04[0x14];
    V2 half;                /* 0x18 */
} Actor;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define RADIUS(o) VCALL(PFF, o, 0x28)
#define HEIGHT(o) VCALL(PFF, o, 0x38)
#define OWNER(s) ((Handle *)VCALL(PFP, s, 0x30))
#define POINT(s) ((V3 *)VCALL(PFP, s, 0x40))

extern s32 D_003F7368;

extern Actor *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern s32 FUN_00144680(Circle *, Box *, V2 *);
extern f32 FUN_001bc918(s32, V3 *, V3 *, f32, void *, void **, s32, s32, s32, s32, s32);

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline void v2_set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline s32 v3_eq(V3 *a, V3 *b) { return a->x == b->x && a->y == b->y && a->z == b->z; }
static inline f32 dist2(V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    return x * x + y * y;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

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

static inline s32 h_ok(Handle *h)
{
    s32 r = 0;

    if (h->n)
        { if (h->n->o) r = 1; }
    return r;
}
static inline s32 h_is(Handle *h, void *o)
{
    s32 r = 0;
    if (!h->n) { if (!o) goto yes; } else if (h->n->o == o) { yes: r = 1; }
    return r;
}

static inline void box_ctor(Box *b, V2 *c, V2 *h, f32 r, s32 yaw, V2 *t)
{
    f32 s, k;
    b->c = *c; b->half = *h; b->r = r;
    s = FUN_00142c98(yaw);
    k = FUN_00142d50(yaw);
    v2_set(t, -k, s);
    b->ax = *t;
    v2_set(t, s, k);
    b->ay = *t;
}
static inline void box_of(Box *b, V2 *h, void *q, V2 *t2, V2 *t3)
{
    V3 *x = POS(q);
    V3 *y = POS(q);
    f32 r;
    s32 yaw;
    v2_set(t2, x->x, y->y);
    r = RADIUS(q);
    yaw = VCALL(PFI, q, 0x18);
    box_ctor(b, t2, h, r, yaw, t3);
}

s32 FUN_002542d8(void *self, void *src)
{
    V3 p;
    V3 a;
    V3 b;
    union { V3 v; V2 n; } u;
    Circle c;
    V2 t;
    Box box;
    V2 t2;
    V2 t3;
    void *hit;
    void *shape = VCALL(PFP, VCALL(PFP, self, 0x120), 0x68);

    p = *POS(handle_target(OWNER(src)));
    if (!VCALL(PFI, src, 0x20))
        return 0;
    if (VCALL(PFI, src, 0x88) & 2) {
        if (v3_eq(&p, POINT(src))) {
            f32 d2, r, top;

            if (actor_get_flags(handle_target(OWNER(src))) & 0x2000) {
                Actor *o = handle_target(OWNER(src));
                Actor *q = o;
                f32 rad;
                s32 yaw;

                a = *POS(self);
                {
                    V3 *x = POINT(src);
                    V3 *y = POS(self);
                    v3_dif(&b, x, y);
                }
                v3_norm(&u.v, &b);
                v3_add(&a, &b);
                v2_set(&u.n, 0.0f, 0.0f);
                v2_set(&t, a.x, a.y);
                rad = RADIUS(self);
                c.c = t;
                c.r = rad;
                box_of(&box, &o->half, q, &t2, &t3);
                if (FUN_00144680(&c, &box, &u.n)) return 1;
            } else {
            d2 = dist2(POS(self), &p);
            r = VCALL(PFF, shape, 0x68);
            { f32 r2 = RADIUS(self); f32 r3 = RADIUS(handle_target(OWNER(src))); r = r + r2 + r3; }
            if (d2 < r * r) {
                top = p.z + HEIGHT(handle_target(OWNER(src)));
                if (POS(self)->z <= p.z && p.z <= POS(self)->z + HEIGHT(self))
                    return 1;
                if (POS(self)->z <= top && top <= POS(self)->z + HEIGHT(self))
                    return 1;
                if (!(p.z <= POS(self)->z) || !(POS(self)->z <= top)) return 0; return 1;  } }
        } else {
            V3 *x = POS(self);
            V3 *y = POINT(src);
            f32 d2 = dist2(x, y);
            f32 r = RADIUS(self);

            r = fmax_s(r, VCALL(PFF, shape, 0x68));
            if (d2 <= r * r) return 1;
        }
    }
    else if (VCALL(PFI, src, 0x88) & 9) {
        f32 d2, r, r2;

        a = *POS(self);
        b = *POS(handle_target(OWNER(src)));
        v3_dif(&u.v, &b, &a);
        d2 = dist2(&a, &b);
        a.z += 36.0f;
        r = VCALL(PFF, shape, 0x78);
        r2 = RADIUS(handle_target(OWNER(src)));
        r = r + r2 + fmax_s(12.0f, RADIUS(self));
        if (d2 <= r * r) {
            f32 k;

            hit = 0;
            k = FUN_001bc918(D_003F7368, &a, &u.v, 1.0f, self, &hit, 0, 0, 1, 0, 1);
            if ((h_ok(OWNER(src)) && h_is(OWNER(src), hit))) return 1; if (k < 0.0f || k >= 1.0f) return 1;
        }
    }
    return 0;
}
