#include "../include/function_names.h"
#include "../include/common.h"

/* ElectricShockwave::ElectricShockwave(ator, raio final). Nomes sao hipoteses. */
typedef struct Shock {
    s32 f0;
    s32 h;          /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    f32 radius;     /* 0x0C */
    f32 max;        /* 0x10 */
    s32 hit[32];    /* 0x14 */
    s32 nhit;       /* 0x94 */
    s32 bolt[24];   /* 0x98 */
} Shock;

extern char D_003B2A50[];
extern Shock *Effect_construct(Shock *, void *);

Shock *ElectricShockwave_construct(Shock *self, void *owner, f32 max)
{
    s32 i;

    Effect_construct(self, owner);
    self->vt = D_003B2A50;
    self->radius = 0;
    self->max = max;
    for (i = 0; i < 24; i++)
        self->bolt[i] = 0;
    for (i = 0; i < 32; i++)
        self->hit[i] = 0;
    self->nhit = 0;
    return self;
}
