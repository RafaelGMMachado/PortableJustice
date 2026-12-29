#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F9D80, 4");

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    /* 0x00 */ void *vtbl;
    char pad004[4];
    /* 0x08 */ f32 f8;
    char pad00C[0x20];
    /* 0x2C */ char *name;
    char pad030[0x28];
    /* 0x58 */ char m58[0x30];
    /* 0x88 */ char m88[0xC];
    /* 0x94 */ s32 f94;
    /* 0x98 */ s16 kind;
    char pad09A[2];
    /* 0x9C */ s32 f9C;
    /* 0xA0 */ s32 fA0;
    /* 0xA4 */ u8 fA4;
    char pad0A5[3];
    /* 0xA8 */ s32 fA8;
    /* 0xAC */ s32 fAC;
} Obj;

extern char D_003C63C0[];
extern char D_003F9D88[];
extern char D_003F9D90[];
extern s32 D_003F9D80;

extern void GameObject_construct_00188550(Obj *, s32, Vec3 *, void *);
extern void StandardModel_construct_002bf378(void *);
extern void StandardEffects_construct_002bf958(void *);
extern void FUN_00181ce8(Obj *);
extern s32 lib_strcasecmp(char *, char *);
extern void FUN_002564f0(Obj *, char *);
extern void FUN_00257b98(Obj *, char *);
extern void FUN_002579d8(Obj *, char *);
extern s32 FUN_00185330(void *, char *, s32);
extern void GameObject_v20(Obj *, s32);
extern void GameObject_v6(Obj *, f32);

Obj *boss_WMLeaderFusionGeneratorTrigger_construct(Obj *self, s32 a, BYREF_PARAM(Vec3, pos), s16 kind, void *env)
{ BYREF_LOCAL(Vec3, pos)
    GameObject_construct_00188550(self, a, &pos, env);
    self->vtbl = D_003C63C0;
    StandardModel_construct_002bf378(self->m58);
    StandardEffects_construct_002bf958(self->m88);
    self->kind = kind;
    self->f9C = 0;
    self->fA0 = 0;
    self->fA8 = 0;
    self->fAC = 0;
    self->f94 = D_003F9D80;
    FUN_00181ce8(self);
    if (lib_strcasecmp(D_003F9D88, self->name)) {
        FUN_002564f0(self, self->name);
        FUN_00257b98(self, self->name);
        FUN_002579d8(self, self->name);
    }
    self->fA4 = FUN_00185330(env, D_003F9D90, 0);
    GameObject_v20(self, 2);
    GameObject_v6(self, self->f8 * 0.6f);
    return self;
}
