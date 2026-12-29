#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad000[0x58];
    /* 0x58 */ void *f58;
} Obj;

extern char D_003E57A8[];

extern s32 FUN_00188b10(Obj *, char *, s32);
extern void *FUN_0017c778(s32);
extern void *ElectricalFieldEffect_construct(void *, Obj *);
extern void *PlasmaForceFieldEffect_construct(void *, Obj *);

void FUN_002a7c68(Obj *self, s32 kind)
{
    if (FUN_00188b10(self, D_003E57A8, 0)) {
        self->f58 = ElectricalFieldEffect_construct(FUN_0017c778(208), self);
    } else if (kind == 0) {
        self->f58 = ElectricalFieldEffect_construct(FUN_0017c778(208), self);
    } else if (kind == 1) {
        self->f58 = PlasmaForceFieldEffect_construct(FUN_0017c778(56), self);
    }
}
