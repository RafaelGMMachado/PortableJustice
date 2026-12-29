/* FUN_002388e0 (SpellRainingArrows): desloca o ponto mirado por um quadro, limitado pelos planos do mapa
   e pela colisao. Nomes sao hipoteses. */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Spell {
    char p000[0x180];
    V3 pos;                 /* 0x180 */
} Spell;

extern s32 FUN_001652c8(V3 *, V3 *, u32 *);
extern s32 FUN_00188228(V3 *, BYREF(V3), s32, V3 *, f32 *, f32);

static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

void FUN_002388e0(Spell *self, BYREF_PARAM(V3, vel))
{ BYREF_LOCAL(V3, vel)
    V3 p;
    u32 mask;
    f32 height;

    FUN_001652c8(&self->pos, &vel, &mask);
    v3_scale(&vel, 1.0f / 60.0f);
    p = self->pos;
    height = 120.0f;
    FUN_00188228(&p, BYREF_ARG(vel), 7, 0, &height, 36.0f);
    self->pos = p;
}
