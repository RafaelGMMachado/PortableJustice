#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    /* 0x000 */ void *vtbl;
    char pad004[0x484];
    /* 0x488 */ s32 f488;
} Obj;

extern char D_003C3AC0[];

extern void ScriptActor_construct(Obj *, s32, Vec3 *, s32, char **);
extern void FUN_00181ce8(Obj *);
extern s32 FUN_002c35f8(Obj *);

Obj *MMPrison_construct(Obj *self, s32 a1, BYREF_PARAM(Vec3, pos), s16 a3, char **env)
{ BYREF_LOCAL(Vec3, pos)
    ScriptActor_construct(self, a1, &pos, a3, env);
    self->vtbl = D_003C3AC0;
    FUN_00181ce8(self);
    self->f488 = FUN_002c35f8(self);
    return self;
}
