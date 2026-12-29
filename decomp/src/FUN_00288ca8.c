/* Traca uma fileira de particulas a partir de pos na direcao dir; do 6o passo em diante emite um
   segundo efeito. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern char D_006C8E40[];
extern char D_006C8E98[];
extern V3 D_004D5838[];
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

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

void RobotBlastRedProjectileEffect_v3(void *self, V3 *pos, V3 *dir)
{
    V3 n = *dir;
    V3 p;
    f32 k;
    s32 i;

    v3_norm(&p, &n);
    k = 0.0f;
    for (i = 0; i < 10; i++) {
        V3 q;

        v3_set(&q, n.x * k, n.y * k, n.z * k);
        v3_set(&p, pos->x + q.x, pos->y + q.y, pos->z + q.z);
        k += 2.0f;
        particle_add(D_006C8E40, &p, D_004D5838, 0.0f);
        if (i >= 5) {
            particle_add(D_006C8E98, &p, D_004D5838, 0.0f);
        }
    }
}
