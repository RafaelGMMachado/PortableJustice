/* FUN_002afb48: solta fagulhas em volta de um personagem: um anel em cada osso 3 a 6 e duas fileiras de riscos entre os
 * ossos 0/1 e 2/7. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct Ent { char *vt; s16 yaw; char p6[0x92]; s32 f98; };

extern u32 D_003F7278;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00188c88(void *);
extern s64 actor_get_flags(void *);
extern void FUN_001894d0(V3 *, void *, s32);
extern void FUN_0018c398(V3 *, V3 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 lib_fixunssfsi(f32);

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
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline f32 rndf(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * 0.000015258789f;
}

void LaserTrap_v24(struct Ent *self)
{
    struct {
        V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; V3 d; f32 p3; V3 e; f32 p4; V3 f; f32 p5;
        V3 g;
        f32 p6;
        V3 h;
        f32 p7;
        V3 i;
        f32 p8;
        V3 j;
        f32 p9;
        V3 k;
        f32 pa;
    } l;
    s32 i, j, n, m;

    if (!self->f98)
        return;
    if (!(actor_get_flags(self) & 0x10))
        return;
    for (i = 3; i < 7; i++) {
        FUN_001894d0(&l.a, self, i);
        for (j = 24; j >= 0; j--) {
            V3 *p = &l.c;

            l.c.x = 2.0f * rndf() - 1.0f;
            l.c.y = 2.0f * rndf() - 1.0f;
            l.c.z = 2.0f * rndf() - 1.0f;
            v3scale(p, p, rsqrt_approx(l.c.x * l.c.x + l.c.y * l.c.y + l.c.z * l.c.z));
            l.b = *p;
            l.b.z = 0.0f;
            v3scale(&l.b, &l.b, rsqrt_approx(l.b.x * l.b.x + l.b.y * l.b.y + l.b.z));
            l.c = l.b;
            v3scale(&l.b, &l.b, 2.0f);
            v3add(&l.c, &l.a, &l.b);
            v3add(&l.e, &l.a, &l.b);
            v3set(&l.f, 0.0f, 0.0f, 200.0f);
            v3add(&l.d, &l.e, &l.f);
            FUN_0018c398(&l.c, &l.d, 0.0f, 255, 0, 0, 128, 255, 0, 0, 128);
        }
    }
    FUN_001894d0(&l.a, self, 0);
    FUN_001894d0(&l.b, self, 1);
    {
        f32 s = FUN_00142d50(self->yaw);

        v3set(&l.c, s, -FUN_00142c98(self->yaw), 0.0f);
    }
    for (n = 24; n >= 0; n--) {
        l.h = l.c;
        v3set(&l.g, -l.h.x, -l.h.y, -l.h.z);
        {
            f32 r = FUN_00188c88(self) * 2.0f;

            l.j = l.c;
            v3scale(&l.i, &l.j, r);
        }
        v3add(&l.d, &l.g, &l.i);
        l.d.z = -1.0f + FUN_00188c88(self) * 2.0f;
        v3scale(&l.d, &l.d, rsqrt_approx(l.d.x * l.d.x + l.d.y * l.d.y + l.d.z * l.d.z));
        l.g = l.d;
        v3scale(&l.d, &l.d, 2.0f);
        v3add(&l.g, &l.a, &l.d);
        v3add(&l.h, &l.b, &l.d);
        FUN_0018c398(&l.g, &l.h, 0.0f, 255, 0, 0, 128, 255, 0, 0, 128);
    }
    FUN_001894d0(&l.d, self, 2);
    l.a = l.d;
    FUN_001894d0(&l.d, self, 7);
    l.b = l.d;
    for (m = 24; m >= 0; m--) {
        l.f = l.c;
        v3scale(&l.e, &l.f, -3.0f);
        {
            f32 r = FUN_00188c88(self) * 6.0f;

            l.k = l.c;
            v3scale(&l.g, &l.k, r);
        }
        v3add(&l.d, &l.e, &l.g);
        l.d.z = -1.0f + FUN_00188c88(self) * 2.0f;
        v3scale(&l.d, &l.d, rsqrt_approx(l.d.x * l.d.x + l.d.y * l.d.y + l.d.z * l.d.z));
        l.e = l.d;
        v3scale(&l.d, &l.d, 2.0f);
        v3add(&l.e, &l.a, &l.d);
        v3add(&l.f, &l.b, &l.d);
        FUN_0018c398(&l.e, &l.f, 0.0f, 255, 0, 0, 128, 255, 0, 0, 128);
    }
}
