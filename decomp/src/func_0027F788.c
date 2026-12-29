#include "../include/function_names.h"
struct V3 { float x, y, z; };
extern int D_003F736C;
extern int D_003FAA5C;
void face_sprite_add(struct V3 *p, float h, float i, int a, int b, int c, int d, int e, short f, int g);

void ParademonProjectileEffect_v4(void *self, struct V3 *src)
{
    struct V3 v = *src;
    face_sprite_add(&v, 10.0f, 35000.0f, 200, 20, 20, 14, D_003FAA5C, D_003F736C * 1000, 7);
}
