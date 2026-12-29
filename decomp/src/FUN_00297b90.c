#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern char D_006CA498[];
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

/* Solta um anel de partículas em volta de pos. */
void FUN_00297b90(V3 *pos, f32 speed)
{
    V3 d;
    s32 ang;

    for (ang = 0; ang < 0xFFFE; ang += 2000) {
        f32 s = FUN_00142c98(ang);
        f32 c = FUN_00142d50(ang);

        v3_set(&d, s, c, 0.0f);
        v3_scale(&d, speed);
        particle_add(D_006CA498, pos, &d, 0.0f);
    }
}
