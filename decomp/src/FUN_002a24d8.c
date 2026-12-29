#include "../include/function_names.h"
typedef int s32;
typedef struct Obj { char *vt; char pad004[0x7C - 4]; void *part[4]; } Obj;
extern char D_003C2998[];
extern void FUN_0017c7e8(void *);
extern void GameObject_destroy(Obj *, s32);
extern void FUN_0017b3b0(Obj *);

void DarkseidFireTower_destroy(Obj *self, s32 flags)
{
    s32 i;

    self->vt = D_003C2998;
    for (i = 0; i < 4; i++)
        FUN_0017c7e8(self->part[i]);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
