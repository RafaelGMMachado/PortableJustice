/* FUN_002d1ca8: emite uma particula na posicao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern char D_006CB998[];
extern V3 D_004D5838;
extern void particle_add(char *, V3 *, V3 *, f32);

void FUN_002d1ca8(V3 *pos) {
    s32 i;

    for (i = 0; i < 1; i++) {
        V3 p = *pos;

        particle_add(D_006CB998, &p, &D_004D5838, 0.0f);
    }
}
