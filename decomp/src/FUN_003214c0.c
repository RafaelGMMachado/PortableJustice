#include "../include/common.h"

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
extern void FUN_00188550(Obj *, s32, V3, void *);
extern s64 FUN_00188fc8(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern s32 FUN_00185330(void *, char *, s32);
extern char *FUN_00185588(void *, char *, s32);
extern s32 FUN_00375d50(const char *, const char *, ...);
extern void FUN_00181ce8(Obj *);

Obj *FUN_003214c0(Obj *self, V3 pos, void *env)
{
    char *s;

    FUN_00188550(self, 0, pos, env);
    self->vt = D_003C70F0;
    FUN_00188fd0(self, FUN_00188fc8(self) | (s64)0x204220200);
    self->f5C = 0.0f;
    self->f6C = 0;
    self->f60 = 3.0f;
    self->f5C = (f32)FUN_00185330(env, D_003F9FF0, 0);
    self->f6C = FUN_00185330(env, D_003FA090, 0) != 0;
    s = FUN_00185588(env, D_003FA098, 0);
    if (s)
        FUN_00375d50(s, D_003FA0A0, &self->f60);
    if (self->f5C == 0.0f)
        self->f5C = 50.0f;
    self->f74 = FUN_00185330(env, D_003EC780, 0) != 0;
    self->f64 = 0.0f;
    self->f70 = 0;
    self->f58 = 0x100000;
    FUN_00181ce8(self);
    return self;
}
