#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

extern s32 lib_fixunssfsi(f32);
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt_(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}
static inline void v3_norm(V3 *v)
{
    f32 k = rsqrt_(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= k;
    v->y *= k;
    v->z *= k;
}
extern u32 D_003F7278;
static inline u32 rnd(void) { D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F; return D_003F7278 >> 16; }
static inline f32 frnd(void) { return (f32)(s32)rnd() * (1.0f / 65536.0f); }
static inline f32 rnd1(void) { return frnd() * 2.0f - 1.0f; }
static inline V3 *v3_normp(V3 *v) { v3_norm(v); return v; }
/* ponto sorteado dentro da esfera de raio 1 */
static inline V3 *rand_ball(V3 *v)
{
    v3_set(v, 0.0f, 0.0f, 0.0f);
    do {
        v3_set(v, rnd1(), rnd1(), rnd1());
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
    return v;
}

typedef struct Obj { char *vt; } Obj;

extern char D_006C8658[], D_006C86B0[], D_003E4548[];
extern void particle_add(char *, V3 *, V3 *, f32);
extern void *FUN_0017b380(s32);
extern Obj *ActorProjectile_construct_0027bd50(void *, void *, V3 *, V3 *, s32, char *);

static inline Obj *make(void *o, void *own, V3 *p, V3 *v) { return ActorProjectile_construct_0027bd50(o, own, p, v, 24, D_003E4548); }
static inline V3 *sc(V3 *v, V3 *t, f32 k) { *t = *v; v3_mul(v, k); return v; }
void AcidVomitEffect_v3(void **self, V3 *pos, V3 *dirp)
{
    V3 dir;
    s32 p0;
    V3 *w;
    V3 a;
    s32 p1;
    V3 b;
    s32 p2;
    V3 c;
    s32 p3;
    V3 d;
    s32 p4;
    V3 e;
    s32 p5;
    V3 g;
    s32 p6;
    s32 i, n;

    dir = *dirp;
    a = *v3_normp(&dir);
    v3_scale(&dir, &dir, 16.0f);
    n = (u16)(rnd() % 100);
    for (i = 9; i >= 0; i--) {
        c = *rand_ball(&d);
        v3_scale(&b, &c, 4.0f);
        v3_add(&a, pos, &b);
        w = &dir;
        e = *rand_ball(&g);
        v3_scale(&c, &e, 5.0f);
        v3_add(&b, w, &c);
        if (n < 20)
            particle_add(D_006C8658, &a, &b, 0.0f);
        else
            particle_add(D_006C86B0, &a, &b, 0.0f);
    }
    if (rnd() % 100 < 3) {
        u16 m = rnd() % 5;

        if (m) {
            i = m;
            do {
            Obj *o;
            V3 *q;

            w = &dir;
            c = *rand_ball(&d);
            v3_scale(&b, &c, 5.0f);
            v3_add(&a, w, &b);
            q = v3_normp(&a);
            sc(&a, &b, 0.35f);
            o = FUN_0017b380(0xD0);
            b = *pos;
            o = make(o, *self, &b, q);
            { char *vt = o->vt; ((void (*)(void *, f32))*(void **)(vt + 0x84))((char *)o + *(s16 *)(vt + 0x80), frnd() * 0.3f + 0.2f); }
            } while (--i);
        }
    }
}
