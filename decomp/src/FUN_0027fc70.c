/* FUN_0027fc70: impacto de um projétil: marca o ponto no chão e solta três rajadas de fagulhas, com um de dois conjuntos
 * de efeitos conforme a opção do objeto. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct Self { char p0[0x14]; char light[0x30]; V3 pos; s32 alt; };

extern u32 D_003F7278;
extern void *D_003F7368;
extern char D_006C7F78[], D_006C7FD0[], D_006C8028[], D_006C8080[], D_006C80D8[], D_006C8130[];

extern void FUN_00173298(void *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 FUN_001b5610(void *, V3 *, f32);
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
static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline f32 rndf(void) { return (f32)(s32)rnd() * 0.000015258789f; }

void DarkSeidSoldierProjectileEffect_v3(struct Self *self, V3 *pos, V3 *dir)
{
    struct {
        V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; V3 d; f32 p3; V3 e; f32 p4; V3 f; f32 p5; V3 g; f32 p6; V3 h; f32 p7;
    } l;
    V3 *p, *q;
    f32 z;
    s32 i;

    l.a = *pos;
    z = FUN_001b5610(D_003F7368, &l.a, 72.0f);
    self->pos = *pos;
    self->pos.z = z + 15.0f;
    FUN_00173298(self->light);
    l.a = *dir;
    q = &l.a;
    v3scale(q, q, rsqrt_approx(l.a.x * l.a.x + l.a.y * l.a.y + l.a.z * l.a.z));
    l.b = *q;
    for (i = 2; i >= 0; i--) {
        f32 k = 1.5f;

        if ((s32)(rnd() % 100) < 5)
            k = 5.0f;
        {
            V3 *p = &l.e;
            l.e.x = 2.0f * rndf() - 1.0f;
            l.e.y = 2.0f * rndf() - 1.0f;
            l.e.z = 2.0f * rndf() - 1.0f;
            v3scale(p, p, rsqrt_approx(l.e.x * l.e.x + l.e.y * l.e.y + l.e.z * l.e.z));
        l.d = *p;
        }
        v3scale(&l.d, &l.d, k);
        v3add(&l.b, pos, &l.d);
        v3sub(&l.d, pos, &l.b);
        v3scale(&l.c, &l.d, 0.15f);
        if (self->alt) {
            q = &l.b;
            particle_add(D_006C8080, q, &l.c, 0.0f);
            v3scale(&l.d, &l.a, 5.0f);
            v3sub(&l.b, &l.b, &l.d);
            particle_add(D_006C8130, q, &l.c, 0.0f);
            {
            V3 *p = &l.h;
            l.h.x = 2.0f * rndf() - 1.0f;
            l.h.y = 2.0f * rndf() - 1.0f;
            l.h.z = 2.0f * rndf() - 1.0f;
            v3scale(p, p, rsqrt_approx(l.h.x * l.h.x + l.h.y * l.h.y + l.h.z * l.h.z));
            l.g = *p;
            }
            v3scale(&l.f, &l.g, 3.0f);
            v3add(&l.d, pos, &l.f);
            l.b = l.d;
            particle_add(D_006C80D8, q, &l.c, 0.0f);
        } else {
            q = &l.b;
            particle_add(D_006C7F78, q, &l.c, 0.0f);
            v3scale(&l.d, &l.a, 5.0f);
            v3sub(&l.b, &l.b, &l.d);
            particle_add(D_006C8028, q, &l.c, 0.0f);
            {
            V3 *p = &l.g;
            l.g.x = 2.0f * rndf() - 1.0f;
            l.g.y = 2.0f * rndf() - 1.0f;
            l.g.z = 2.0f * rndf() - 1.0f;
            v3scale(p, p, rsqrt_approx(l.g.x * l.g.x + l.g.y * l.g.y + l.g.z * l.g.z));
            l.f = *p;
            }
            v3scale(&l.e, &l.f, 3.0f);
            v3add(&l.d, pos, &l.e);
            l.b = l.d;
            particle_add(D_006C7FD0, q, &l.c, 0.0f);
        }
    }
}
