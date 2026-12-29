/* FUN_002e1a38: converte coluna/linha de uma grade de 120 em posicao. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline f32 cell(s32 i, f32 base) { return (f32)i * 120.0f + base; }

V3 *FUN_002e1a38(V3 *out, void *self, s32 ix, s32 iy) {
    v3_set(out, cell(ix, -360.0f) + 60.0f, cell(iy, -720.0f) + 60.0f, -18.0f);
    return out;
}
