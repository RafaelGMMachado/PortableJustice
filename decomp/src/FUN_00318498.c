#include "../include/function_names.h"
typedef signed short s16; typedef int s32;
typedef struct V3 { s32 a; s32 b; s32 c; } V3;
typedef struct Obj { char *vt; char pad004[0x488 - 4]; s32 f488; s32 f48C; s32 f490; void *target; } Obj;
extern char D_003C6C60[];
extern void ScriptActor_construct(Obj *, s32, V3 *, s32, s32);
extern void handle_set(void **, void *);
extern void FUN_00181ce8(Obj *);

Obj *boss_DDCloneFromCloner_construct(Obj *self, s32 a1, V3 *v, s16 a3, s32 arg5)
{
    V3 t = *v;

    ScriptActor_construct(self, a1, &t, a3, arg5);
    self->f488 = 1;
    self->f490 = 0;
    self->target = 0;
    self->vt = D_003C6C60;
    self->f48C = 1;
    handle_set(&self->target, 0);
    FUN_00181ce8(self);
    return self;
}
