/* FUN_001b8028: monta dois conjuntos de seis planos (frustum) a partir de uma matriz 3x3 com posicao
 * em +0x24, e os sinais das normais por plano. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Plane { f32 x, y, z, w; } Plane;
typedef struct Mtx { f32 m[9]; V3 pos; } Mtx;

asm(".extern D_003F8540, 1");
extern s8 D_003F8540;
extern f32 D_003FB194;
extern V3 D_006BEFC0[6];
extern V3 D_006BF068[6];
extern Plane D_006BEF60[6];
extern Plane D_006BF008[6];
extern u8 D_006C1DC8[6][3];
extern u8 D_006C1DE0[6][3];

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 pdot(const Plane *p, const V3 *c)
{
    return p->x * c->x + p->y * c->y + p->z * c->z;
}

#define BUILD(P, N) \
    for (i = 0; i < 6; i++) { \
        P[i].x = N[i].x * self->m[0] + N[i].y * self->m[1] + N[i].z * self->m[2]; \
        P[i].y = N[i].x * self->m[3] + N[i].y * self->m[4] + N[i].z * self->m[5]; \
        P[i].z = N[i].x * self->m[6] + N[i].y * self->m[7] + N[i].z * self->m[8]; \
        P[i].w = -pdot(&P[i], &c); \
    }
#define SIGNS(F, P) \
    for (i = 0; i < 6; i++) { \
        F[i][0] = P[i].x > 0.0f; \
        F[i][1] = P[i].y > 0.0f; \
        F[i][2] = P[i].z > 0.0f; \
    }

void frustum_build(Mtx *self)
{
    V3 c;
    V3 t;
    V3 u;
    s32 i;
    V3 *n = D_006BEFC0;

    v3_set(&t, -self->pos.x, -self->pos.y, -self->pos.z);
    c.x = t.x * self->m[0] + t.y * self->m[1] + t.z * self->m[2];
    c.y = t.x * self->m[3] + t.y * self->m[4] + t.z * self->m[5];
    c.z = t.x * self->m[6] + t.y * self->m[7] + t.z * self->m[8];
    t = n[0];
    u = n[1];
    if (D_003F8540 != 0) {
        if (D_003F8540 == 1 || D_003F8540 == 3) {
            n[0].x = 1.0f;
            n[0].y = 0.0f;
            n[0].z = 0.0f;
        }
        if (D_003F8540 == 2 || D_003F8540 == 3) {
            n[1].x = -1.0f;
            n[1].y = 0.0f;
            n[1].z = 0.0f;
        }
    }
    BUILD(D_006BEF60, n)
    D_006BEF60[4].w += D_003FB194;
    D_006BEF60[5].w -= 18.0f;
    n[0] = t;
    n[1] = u;
    SIGNS(D_006C1DC8, D_006BEF60)
    {
        V3 *q = D_006BF068;
        BUILD(D_006BF008, q)
    }
    D_006BF008[4].w += D_003FB194;
    D_006BF008[5].w -= 18.0f;
    SIGNS(D_006C1DE0, D_006BF008)
}
