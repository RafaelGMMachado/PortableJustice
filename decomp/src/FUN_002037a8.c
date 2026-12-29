/* FUN_002037a8: destrutor de SpellSuperPunch (vtable D_003B9210). Solta os efeitos de +0x40 e +0x44, zera o
 * vetor do modelo do dono, chama o destrutor da base e, com o bit 0 de flags, libera o objeto. */
#include "../include/function_names.h"
typedef int s32;
typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Model {
    char p000[0x390];
    V3 v390;
} Model;

typedef struct Obj {
    char p000[0x49C];
    Model *model; /* +0x49C */
} Obj;

typedef struct SuperPunch {
    char p00[0x10];
    Obj *obj;     /* +0x10 */
    char p14[0x2C - 0x14];
    char *vt;     /* +0x2C */
    char p30[0x40 - 0x30];
    s32 fx;       /* +0x40 */
    s32 fx2;      /* +0x44 */
} SuperPunch;

extern char D_003B9210[];
extern void Spell_destroy(void *, s32);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(s32);

static inline void v3_set(V3 *v, s32 x, s32 y, s32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void SpellSuperPunch_destroy(SuperPunch *self, s32 flags)
{
    self->vt = D_003B9210;
    FUN_001a4038(self->fx);
    if (self->fx == -1)
        FUN_001a4038(self->fx2);
    if (self->obj->model != 0) {
        V3 z;
        v3_set(&z, 0, 0, 0);
        self->obj->model->v390 = z;
    }
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
