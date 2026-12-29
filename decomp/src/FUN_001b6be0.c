#include "../include/function_names.h"
#include "../include/common.h"

/* Diz se um ponto dentro do raio tem visada livre até o alvo global.
 * Nomes são hipóteses. */
typedef struct V3 { f32 x, y, z; } V3;

asm(".extern D_003FB188, 4");
extern V3 D_006BEF50;
extern void *D_003FB184;
extern f32 D_003FB188;
extern void *D_003FB18C;
extern f32 D_003FB190;
extern f32 FUN_001bc918(void *, V3 *, V3 *, f32, void *, s32, s32, s32, s32, s32, s32);

s32 route_point_sees_goal(V3 *p)
{
    f32 dx = p->x - D_006BEF50.x;
    f32 dy = p->y - D_006BEF50.y;
    V3 from;
    V3 dir;
    V3 *f;

    if (dx * dx + dy * dy > D_003FB190)
        return 0;
    f = &from;
    f->x = p->x;
    *&f->z = D_003FB188;
    *&f->y = p->y;
    *&dir.x = D_006BEF50.x - p->x;
    *&dir.y = D_006BEF50.y - p->y;
    dir.z = 0.0f;
    return FUN_001bc918(D_003FB18C, f, &dir, 1200.0f, D_003FB184, 0, 0, 0, 1, 0, 0) > 0.98f ? 1 : 0;
}
