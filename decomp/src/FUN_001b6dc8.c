#include "../include/function_names.h"
#include "../include/common.h"

/* Diz se um ponto está fora do raio ou com a visada livre até o alvo global.
 * Nomes são hipóteses. */
typedef struct V3 { f32 x, y, z; } V3;

extern V3 D_006BEF50;
extern void *D_003FB184;
extern f32 D_003FB188;
extern void *D_003FB18C;
extern f32 D_003FB190;
extern f32 FUN_001bc918(void *, V3 *, V3 *, f32, void *, s32, s32, s32, s32, s32, s32);

static inline void set_from(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    *&r->z = z;
    *&r->y = y;
}

static inline void set_dir(V3 *r, f32 x, f32 y, f32 z)
{
    *&r->x = x;
    *&r->y = y;
    r->z = z;
}

s32 route_point_is_far_or_visible(V3 *p)
{
    f32 dx = p->x - D_006BEF50.x;
    f32 dy = p->y - D_006BEF50.y;
    f32 d = dx * dx + dy * dy;
    V3 from;
    V3 dir;
    V3 *f;

    if (d > D_003FB190)
        return 1;
    if (D_003FB190 > 14400.0f && d < 14400.0f)
        return 0;
    f = &from;
    set_from(f, p->x, p->y, D_003FB188);
    set_dir(&dir, D_006BEF50.x - p->x, D_006BEF50.y - p->y, 0.0f);
    if (FUN_001bc918(D_003FB18C, f, &dir, 1200.0f, D_003FB184, 0, 0, 0, 1, 0, 0) < 0.75f)
        return 1;
    return 0;
}
