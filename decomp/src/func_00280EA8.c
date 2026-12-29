#include "../include/function_names.h"
struct V3 { float x, y, z; };
extern int D_003F736C;
extern int D_003FAC0C;
void face_sprite_add(struct V3 *p, float h, float i, int a, int b, int c, int d, int e, short f, int g);

void DarkSeidSoldierProjectileEffect_v4(void *self, struct V3 *src)
{
    struct V3 v = *src;
    face_sprite_add(&v, 10.0f, 45000.0f, 176, 40, 20, 24, D_003FAC0C, D_003F736C * 250, 7);
}
