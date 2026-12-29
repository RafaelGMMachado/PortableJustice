#include "../include/function_names.h"
struct V3 { float x, y, z; };
struct O { char pad[0x14]; int kind; };
extern char D_006C9310[];
extern char D_004D5838[];
void FUN_00155788(struct V3 *p, char *a, char *b, float f);

void WhiteMartianPistolParticleEffect_v5(struct O *self, struct V3 *src)
{
    float f;
    struct V3 v;
    if (self->kind == 4) {
        f = 1.0f;
    } else if (self->kind == 30) {
        f = 4.0f;
    } else {
        f = 5.0f;
    }
    v = *src;
    FUN_00155788(&v, D_006C9310, D_004D5838, f);
}
