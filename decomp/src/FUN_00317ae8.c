/* FUN_00317ae8: pega posicao e direcao de dois ossos (0x1E e 0x1F), aumenta as direcoes e
 * emite particulas nos dois. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern char D_006CE950[];

extern void FUN_00259790(void *, s32, V3 *, V3 *);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 k) {
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

void FUN_00317ae8(void *self) {
    V3 a, b, c, d;

    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 0.0f, 0.0f);
    v3_set(&c, 0.0f, 0.0f, 0.0f);
    v3_set(&d, 0.0f, 0.0f, 0.0f);
    FUN_00259790(self, 0x1E, &a, &c);
    FUN_00259790(self, 0x1F, &b, &d);
    v3_scale(&c, &c, 10.0f);
    v3_scale(&d, &d, 10.0f);
    particle_add(D_006CE950, &a, &c, 0.0f);
    particle_add(D_006CE950, &b, &d, 0.0f);
}
