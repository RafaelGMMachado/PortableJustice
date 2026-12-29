#include "../include/function_names.h"
typedef int s32;
typedef struct Obj { void *vt; char pad004[0x12F8 - 4]; s32 handle; } Obj;
extern char D_003C4910[];
extern void FUN_002e5ad0(Obj *);
extern void FUN_001a4038(s32);
extern void ScriptActor_destroy(Obj *, s32);
extern void FUN_0017b3b0(Obj *);

static inline void release(Obj *self)
{
    if (self->handle != -1) {
        FUN_001a4038(self->handle);
        self->handle = -1;
    }
}

void boss_FlyingHead_destroy(Obj *self, s32 flags)
{
    self->vt = D_003C4910;
    FUN_002e5ad0(self);
    release(self);
    ScriptActor_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
