/* Limita um vetor da câmera: x e y entre -3,5 e 3,5, z entre -1 e 1. O primeiro argumento é o
   `this` do método, sem uso. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

extern s32 D_003F6ED0;

void FUN_0010d130(void *self, V3 *v)
{
    if (D_003F6ED0 == 0) {
        if (v->x > 3.5f)
            v->x = 3.5f;
        else if (v->x < -3.5f)
            v->x = -3.5f;
        if (v->y > 3.5f)
            v->y = 3.5f;
        else if (v->y < -3.5f)
            v->y = -3.5f;
        if (v->z > 1.0f)
            v->z = 1.0f;
        else if (v->z < -1.0f)
            v->z = -1.0f;
    }
}
