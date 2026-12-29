#include "../include/function_names.h"
typedef int s32;
typedef struct Obj { void *vt; char pad004[0xB8 - 4]; void *target; char pad[4]; } Obj;
extern char D_003BD238[];
extern void *handle_target(void *);
extern void FUN_00182110(void *);
extern void list_free_all(void *);
extern void GameObject_destroy(Obj *, s32);
extern void FUN_0017b3b0(Obj *);

void ButtonPressMiniGame_destroy(Obj *self, s32 flags)
{
    void **h = &self->target;

    self->vt = D_003BD238;
    if (*h != 0)
        FUN_00182110(handle_target(h));
    list_free_all((char *)self + 0xBC);
    list_free_all(h);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
