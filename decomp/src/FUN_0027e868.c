#include "../include/function_names.h"
struct V3 { float x, y, z; };
extern char D_006C7D68[];
extern char D_004D5838[];
void FUN_001552e0(struct V3 *p, float f, int a, int b, char *c, char *d);

void WallGunProjectileEffect_v5(void *self, struct V3 *src)
{
    int i;
    for (i = 2; i >= 0; i--) {
        struct V3 v = *src;
        FUN_001552e0(&v, 3.5f, 12, 26, D_006C7D68, D_004D5838);
    }
}
