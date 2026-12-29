/* Anda com uma esfera ate 10 vezes, deslizando nas paredes. Nomes sao hipoteses. */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;

extern s32 D_003F7368;
extern f32 FUN_001b74e0(s32, V3 *, V3 *, f32, s32, V3 *, f32 *);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3mul(V3 *r, V3 *a, f32 k) { r->x = a->x * k; r->y = a->y * k; r->z = a->z * k; }
static inline void v3addto(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }
static inline f32 v3dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

s32 FUN_00188228(V3 *pos, BYREF_PARAM(V3, dir), s32 mask, V3 *outN, f32 *height, f32 r)
{ BYREF_LOCAL(V3, dir)
    V3 *dp = &dir;
    V3 p = *pos;
    V3 n;
    s32 hit = 0;
    s32 i;
    f32 left = 1.0f;

    v3set(&n, 0.0f, 0.0f, 0.0f);
    for (i = 10; i != -1 && 0.001f < left; i--) {
        V3 step, t;
        f32 f;

        v3set(&step, 0.0f, 0.0f, 0.0f);
        v3mul(&step, dp, left);
        f = FUN_001b74e0(D_003F7368, &p, &step, r, mask, &n, height);
        left -= f;
        v3scale(&t, &step, f);
        v3addto(&p, &t);
        if (0.001f < left) {
            f32 d = -v3dot(&n, dp) + 0.001f;

            hit = 1;
            if (0.0f < d) {
                v3scale(&t, &n, d);
                v3addto(dp, &t);
            }
        }
    }
    /* Sem codigo: so soma usos, para a ordem de prioridade do global-alloc (i, outN, pos, hit) ser a do jogo. */
    asm("" : : "r"(pos), "r"(outN), "r"(hit), "r"(i), "r"(i), "r"(i), "r"(i));
    *pos = p;
    if (outN)
        *outN = n;
    return hit;
}
