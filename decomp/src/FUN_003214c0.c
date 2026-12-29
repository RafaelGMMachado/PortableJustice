#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Obj {
    char *vt;
    char pad4[0x54];
    s32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    char pad68[4];
    s32 f6C;
    s32 f70;
    s32 f74;
} Obj;

extern char D_003C70F0[];
extern char D_003F9FF0[];
extern char D_003FA090[];
extern char D_003FA098[];
extern char D_003FA0A0[];
extern char D_003EC780[];
extern void GameObject_construct_00188550(Obj *, s32, BYREF(V3), void *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern s32 FUN_00185330(void *, char *, s32);
extern char *FUN_00185588(void *, char *, s32);
extern s32 lib_sscanf(const char *, const char *, ...);
extern void FUN_00181ce8(Obj *);

Obj *SteamVent_construct(Obj *self, BYREF_PARAM(V3, pos), void *env)
{ BYREF_LOCAL(V3, pos)
    char *s;

    GameObject_construct_00188550(self, 0, BYREF_ARG(pos), env);
    self->vt = D_003C70F0;
    FUN_00188fd0(self, actor_get_flags(self) | (s64)0x204220200);
    self->f5C = 0.0f;
    self->f6C = 0;
    self->f60 = 3.0f;
    self->f5C = (f32)FUN_00185330(env, D_003F9FF0, 0);
    self->f6C = FUN_00185330(env, D_003FA090, 0) != 0;
    s = FUN_00185588(env, D_003FA098, 0);
    if (s)
        lib_sscanf(s, D_003FA0A0, &self->f60);
    if (self->f5C == 0.0f)
        self->f5C = 50.0f;
    self->f74 = FUN_00185330(env, D_003EC780, 0) != 0;
    self->f64 = 0.0f;
    self->f70 = 0;
    self->f58 = 0x100000;
    FUN_00181ce8(self);
    return self;
}
