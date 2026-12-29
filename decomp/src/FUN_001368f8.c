#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Obj {
    s32 f0;
    s32 f4;
    const void *vt;
    u8 fC;
    char padD[3];
    s32 f10;
    s32 f14;
    s32 f18;
    f32 f1C;
    f32 f20;
    s32 f24;
    s32 f28;
    f32 f2C;
    char pad30[4];
    s32 f34;
    s32 f38;
    s32 f3C;
    void *f40;
} Obj;

extern char D_003B2F70[];
extern void Effect_construct(Obj *, void *);
extern s32 FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, void *);
extern void FUN_00136b58(Obj *);

Obj *EffectProjectileSwoosh_construct(Obj *self, void *actor, f32 time, s32 v14, f32 v20, f32 v1c, s32 v24, s32 v28,
                  s32 v34, s32 v38, s32 v3c, void *v40)
{
    Effect_construct(self, actor);
    self->f18 = 0;
    self->f3C = v3c;
    self->f38 = v38;
    self->f14 = v14;
    self->f40 = v40;
    self->f34 = v34;
    self->f2C = time;
    self->f24 = v24;
    self->f1C = v1c;
    self->f20 = v20;
    self->f28 = v28;
    self->vt = D_003B2F70;
    self->fC |= 1;
    self->f10 = FUN_0018de00(v24, v28, time, 2, v34, v38, v3c, v40);
    FUN_00136b58(self);
    FUN_00136b58(self);
    return self;
}
