#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;

typedef struct Sub {
    char *vt;           /* 0x00 */
    f32 f4;             /* 0x04 */
    s16 f8;             /* 0x08 */
    s64 f10;            /* 0x10 */
    s32 f18;            /* 0x18 */
    s32 f1C;            /* 0x1C */
} Sub;

typedef struct Part108 {
    s32 f0;             /* 0x108 */
    f32 f4;             /* 0x10C */
    s32 f8;             /* 0x110 */
} Part108;

typedef struct Obj {
    char *vt;           /* 0x00 */
    char pad4[0x94];
    Sub sub;            /* 0x98 */
    char xB8[0x30];     /* 0xB8 */
    char xE8[0x20];     /* 0xE8 */
    s32 f108;
    f32 f10C;
    s32 f110;
    char pad114[0x10];
    s32 f124;
    s32 f128;
    char x12C[0x44];    /* 0x12C */
    s32 f170;
} Obj;

asm(".extern D_003F9D80, 4");

extern char D_003C6250[];
extern char D_003BC860[];
extern char D_003EA6A8[];
extern char D_003EA6B8[];
extern Obj *D_003F9D80;

void Zappo_construct(Obj *self, void *owner, BYREF(V3) pos, s32 arg);
void ICreature_construct_003941f0(Sub *self);
char *StandardModel_construct_002bf378(char *self);
char *StandardEffects_construct_002bf958(char *self);
char *FUN_001a5ad0(char *self, char *a, char *b);
s64 actor_get_flags(Obj *self);
void FUN_00188fd0(Obj *self, s64 flags);
void FUN_00183178(Obj *self);
void GameObject_v20(Obj *self, u16 v);

static inline void sub_ctor(Sub *s)
{
    ICreature_construct_003941f0(s);
    s->vt = D_003BC860;
    s->f1C = 0;
    s->f8 = 0;
    s->f10 = 0;
    s->f18 = 0;
    s->f4 = 8.0f;
}

Obj *boss_WMLeaderFusionGenerator_construct(Obj *self, void *owner, BYREF_PARAM(V3, pos), s32 unused, s32 arg)
{ BYREF_LOCAL(V3, pos)
    Zappo_construct(self, owner, BYREF_ARG(pos), arg);
    self->vt = D_003C6250;
    sub_ctor(&self->sub);
    StandardModel_construct_002bf378(self->xB8);
    StandardEffects_construct_002bf958(self->xE8);
    self->f128 = -1;
    self->f108 = 0;
    self->f124 = 0;
    self->f10C = 1.0f;
    FUN_001a5ad0(self->x12C, D_003EA6A8, D_003EA6B8);
    self->f170 = -1;
    D_003F9D80 = self;
    self->f110 = 0;
    FUN_00188fd0(self, actor_get_flags(self) & ~(s64)0x1800000000);
    FUN_00183178(self);
    GameObject_v20(self, 2);
    return self;
}
