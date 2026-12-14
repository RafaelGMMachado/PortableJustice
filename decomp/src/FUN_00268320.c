/* Construtor derivado de FUN_00188550: componentes em +0x58/+0x298/+0x2C8/+0x308/+0x328. */
#include "../include/common.h"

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

extern void FUN_00188550(Obj *self, s32 a, Vec3 *pos);
extern void FUN_00267c48(void *m, Obj *owner);
extern void FUN_002bf378(void *m);
extern void FUN_002bf538(void *m);
extern void FUN_003941f0(Sub *m);
extern void FUN_002bf958(void *m);
extern s64 FUN_00188fc8(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern void FUN_00188f60(void *o, s32 v);
extern void FUN_00258288(void *o);
extern void FUN_00181df0(void *o);
extern s32 FUN_00378eb8(char *a, char *b);

Obj *FUN_00268320(Obj *self, s32 a, Vec3 pos)
{
    Sub *sub = &self->sub;

    FUN_00188550(self, a, &pos);
    self->vt = D_003BC288;
    FUN_00267c48((char *)self + 0x58, self);
    FUN_002bf378((char *)self + 0x298);
    FUN_002bf538((char *)self + 0x2C8);
    FUN_003941f0(sub);
    self->sub.vt = D_003BC860;
    sub->f4 = 8.0f;
    sub->f8 = 0;
    sub->f10 = 0;
    sub->f18 = 0;
    sub->f1C = 0;
    FUN_002bf958((char *)self + 0x328);
    FUN_00188fd0(self, FUN_00188fc8(self) | 0x1000);
    FUN_00188f60(self, 2);
    FUN_00258288(self);
    FUN_00181df0(self);
    if (FUN_00378eb8(self->name, D_003F9438) || FUN_00378eb8(self->name, D_003F9440)) {
        FUN_00188fd0(self, FUN_00188fc8(self) | 0x2000);
    }
    return self;
}
