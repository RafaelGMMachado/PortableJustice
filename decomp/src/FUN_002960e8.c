#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj {
    void *vt;
    char pad4[0x54];
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64[100];
    s32 f1F4[60];
    s32 f2E4[10];
    s32 f30C;
    s16 h310;
    s16 h312;
    s16 h314;
} Obj;

extern char D_003BE988[];
extern char D_003E4988[];
extern V3 D_006BC8F0;
extern void GameObject_construct_00188550(Obj *, char *, V3 *, s32);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern void FUN_00181ce8(Obj *);

Obj *dirty_ParticleEffectQueue_construct(Obj *self)
{
    s32 i;

    GameObject_construct_00188550(self, D_003E4988, &D_006BC8F0, 0);
    self->f58 = 0;
    self->f5C = 0;
    self->vt = D_003BE988;
    self->f60 = 0;
    self->f30C = 0;
    self->h310 = 0;
    self->h312 = 0;
    self->h314 = 0;
    for (i = 0; i < 100; i++)
        self->f64[i] = 0;
    for (i = 0; i < 60; i++)
        self->f1F4[i] = 0;
    for (i = 0; i < 10; i++)
        self->f2E4[i] = 0;
    FUN_00188fd0(self, actor_get_flags(self) | (((s64)0x8000 << 22) | 0x200));
    FUN_00181ce8(self);
    return self;
}
