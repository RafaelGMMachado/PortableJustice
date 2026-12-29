#include "../include/common.h"
#include "../include/ee_abi.h"

/* Procura no cenário um objeto que toque a caixa em volta de um ponto. Nomes são hipóteses. */
typedef struct V3 { f32 x, y, z; } V3;

typedef struct Hit {
    char pad[0x10];
    f32 f10;
} Hit;

extern void FUN_001bb270(void *, BYREF(V3), BYREF(V3), Hit **, s32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

s32 FUN_001bb488(void *tree, V3 *p, f32 *out, f32 r)
{
    V3 c = *p;
    Hit *hit[2];
    V3 mn;
    V3 mx;

    v3_set(&mn, c.x - r - 1.0f, c.y - r - 1.0f, c.z - 1.0f);
    v3_set(&mx, c.x + r + 1.0f, c.y + r + 1.0f, c.z + 60.0f);
    FUN_001bb270(tree, BYREF_ARG(mn), BYREF_ARG(mx), hit, 2);
    if (out && hit[0])
        *out = hit[0]->f10;
    return hit[0] != 0;
}
