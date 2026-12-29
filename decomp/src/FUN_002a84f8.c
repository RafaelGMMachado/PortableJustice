#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj { void *vt; char pad4[0x54]; s32 f58; } Obj;
extern s32 D_003C1EF8[];
void FUN_00181ef8(Obj *self);
void StandardModel_destroy(void *member, s32 flags);
void GameObject_destroy(Obj *self, s32 flags);
void FUN_0017b3b0(void *p);

void CylindricalForceField_destroy(Obj *self, s32 flags) {
    self->vt = D_003C1EF8;
    FUN_00181ef8(self);
    StandardModel_destroy(&self->f58, 2);
    GameObject_destroy(self, 0);
    if (flags & 1) FUN_0017b3b0(self);
}
