/* Construtor derivado de FUN_00188550: componentes em +0x58/+0x298/+0x2C8/+0x308/+0x328. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    /* 0x00 */ char *vt;
    /* 0x04 */ f32 f4;
    /* 0x08 */ u16 f8;
    /* 0x0A */ u16 pad0A[3];
    /* 0x10 */ s64 f10;
    /* 0x18 */ s32 f18;
    /* 0x1C */ s32 f1C;
} Sub;

typedef struct {
    /* 0x000 */ char *vt;
    char pad004[0x28];
    /* 0x02C */ char *name;
    char pad030[0x2D8];
    /* 0x308 */ Sub sub;
} Obj;

extern char D_003BC288[];
extern char D_003BC860[];
extern char D_003F9438[];
extern char D_003F9440[];

extern void GameObject_construct_00188550(Obj *self, s32 a, Vec3 *pos, s32 i30);
extern void ImmobileBehavior_construct(void *m, Obj *owner);
extern void StandardModel_construct_002bf378(void *m);
extern void StandardScripting_construct(void *m);
extern void ICreature_construct_003941f0(Sub *m);
extern void StandardEffects_construct_002bf958(void *m);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern void GameObject_v20(void *o, s32 v);
extern void FUN_00258288(void *o);
extern void FUN_00181df0(void *o);
extern s32 lib_strstr(char *a, char *b);

Obj *TileActor_construct(Obj *self, s32 a, BYREF_PARAM(Vec3, pos), s32 i30)
{ BYREF_LOCAL(Vec3, pos)
    Sub *sub = &self->sub;

    GameObject_construct_00188550(self, a, &pos, i30);
    self->vt = D_003BC288;
    ImmobileBehavior_construct((char *)self + 0x58, self);
    StandardModel_construct_002bf378((char *)self + 0x298);
    StandardScripting_construct((char *)self + 0x2C8);
    ICreature_construct_003941f0(sub);
    self->sub.vt = D_003BC860;
    sub->f4 = 8.0f;
    sub->f8 = 0;
    sub->f10 = 0;
    sub->f18 = 0;
    sub->f1C = 0;
    StandardEffects_construct_002bf958((char *)self + 0x328);
    FUN_00188fd0(self, actor_get_flags(self) | 0x1000);
    GameObject_v20(self, 2);
    FUN_00258288(self);
    FUN_00181df0(self);
    if (lib_strstr(self->name, D_003F9438) || lib_strstr(self->name, D_003F9440)) {
        FUN_00188fd0(self, actor_get_flags(self) | 0x2000);
    }
    return self;
}
