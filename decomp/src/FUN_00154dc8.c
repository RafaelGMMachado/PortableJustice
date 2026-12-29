#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;

typedef struct Obj {
    const void *vt;
    char p04[0xC];
    u8 f10;
    char p11[0x47];
    char name[10];
    char name2[0x22];
    s32 f84;
    s32 f88;
    s32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
    s16 sA0;
    s16 sA2;
} Obj;

extern const char D_003B5C58[];
extern void GameObject_construct_00188550(Obj *, s32, Vec3 *, s32);
extern u64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, u64);
extern void lib_strcpy(char *, const char *);
extern void FUN_001485d0(char *, const char *);
extern u32 FUN_00188c60(Obj *);
extern void FUN_00181ce8(Obj *);

Obj *FlyingText_construct(Obj *self, BYREF_PARAM(Vec3, pos), const char *name, s32 a3, s32 a4, s32 a5, s32 a6, const char *name2)
{ BYREF_LOCAL(Vec3, pos)
    u32 k;
    s32 time;

    GameObject_construct_00188550(self, 0, &pos, 0);
    self->vt = D_003B5C58;
    FUN_00188fd0(self, actor_get_flags(self) | 0x04800200);
    self->f9C = 0;
    if (name != 0)
        lib_strcpy(self->name, name);
    else
        self->f9C = 1;
    if (name2 != 0)
        FUN_001485d0(self->name2, name2);
    self->f90 = a3;
    self->f94 = a4;
    self->f8C = a5;
    self->f98 = a6;
    k = 60;
    self->f84 = FUN_00188c60(self) % k - 30;
    self->f88 = FUN_00188c60(self) % 60 - 30;
    self->f10 = 0xF0;
    FUN_00181ce8(self);
    if (self->f98 == 1 || self->f98 == 2) {
        time = 180;
    } else if (self->f98 != 0) {
        time = (self->f98 - 2) * k;
        self->f98 = 0;
    } else {
        time = 30;
    }
    self->sA2 = time;
    asm("");
    self->sA0 = 0x80;
    return self;
}
