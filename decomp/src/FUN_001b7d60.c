#include "../include/function_names.h"
#include "../include/common.h"

/* Planos do campo de visão: seis normais para o recorte e seis para a tela, normalizadas. */
typedef struct { f32 x, y, z; } V3;

extern f32 lib_tanf(f32); /* tanf */
extern f32 sqrtf(f32);        /* FUN_0036e610 */

asm(".extern D_003F8594, 4");
extern f32 D_003F8594;
extern V3 D_006BEFC0[6];
extern V3 D_006BF068[6];

#define DEG 0.0174532925f

static inline void norm(V3 *v) {
    f32 l = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= l;
    v->y *= l;
    v->z *= l;
}

void FUN_001b7d60(f32 fov, f32 ax, f32 fov2, f32 ay) {
    s32 i;
    f32 t, y, u;

    D_003F8594 = 477.5f / lib_tanf(fov * DEG * 0.5f);
    t = lib_tanf((fov + 1.0f) * DEG * 0.5f);
    y = t * ay;
    t *= ax;
    D_006BEFC0[2].x = 0.0f; D_006BEFC0[2].y = 1.0f; D_006BEFC0[2].z = y;
    D_006BEFC0[3].x = 0.0f; D_006BEFC0[3].y = -1.0f; D_006BEFC0[3].z = y;
    D_006BEFC0[0].x = 1.0f; D_006BEFC0[0].y = 0.0f; D_006BEFC0[0].z = t;
    D_006BEFC0[1].x = -1.0f; D_006BEFC0[1].y = 0.0f; D_006BEFC0[1].z = t;
    D_006BEFC0[4].x = 0.0f; D_006BEFC0[4].y = 0.0f; D_006BEFC0[4].z = -1.0f;
    D_006BEFC0[5].x = 0.0f; D_006BEFC0[5].y = 0.0f; D_006BEFC0[5].z = 1.0f;
    for (i = 0; i < 6; i++) {
        norm(&D_006BEFC0[i]);
    }
    u = lib_tanf(fov2 * DEG * 0.5f);
    D_006BF068[2].x = 0.0f; D_006BF068[2].y = 1.0f; D_006BF068[2].z = u;
    D_006BF068[3].x = 0.0f; D_006BF068[3].y = -1.0f; D_006BF068[3].z = u;
    D_006BF068[0].x = 1.0f; D_006BF068[0].y = 0.0f; D_006BF068[0].z = u * ax;
    D_006BF068[1].x = -1.0f; D_006BF068[1].y = 0.0f; D_006BF068[1].z = u * ax;
    D_006BF068[4].x = 0.0f; D_006BF068[4].y = 0.0f; D_006BF068[4].z = -1.0f;
    D_006BF068[5].x = 0.0f; D_006BF068[5].y = 0.0f; D_006BF068[5].z = 1.0f;
    for (i = 0; i < 6; i++) {
        norm(&D_006BF068[i]);
    }
}
