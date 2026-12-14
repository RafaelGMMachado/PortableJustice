#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Mgr {
    VEntry *vt;
} Mgr;

typedef struct Obj {
    void *vt;
    char pad4[0x54];
    char f58[0x30];
    s32 f88;
    s32 f8C;
    s32 f90;
} Obj;

extern char D_003C1EF8[];
extern char D_003F9900[];
extern char D_006C7400[];
extern void FUN_00188550(Obj *, char *, V3 *, s32);
extern void FUN_002bf378(char *);
extern void FUN_00188e30(Obj *, V3 *);
extern void FUN_00181ce8(Obj *);
extern Mgr *FUN_00279090(char *);
extern s64 FUN_00188fc8(Obj *);
extern void FUN_00188fd0(Obj *, s64);

typedef void (*SetFn)(void *, f32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

Obj *FUN_002a8420(Obj *self, V3 *pos)
{
    V3 p = *pos;
    Mgr *m;

    FUN_00188550(self, D_003F9900, &p, 0);
    self->vt = D_003C1EF8;
    FUN_002bf378(self->f58);
    self->f8C = 0;
    self->f90 = 0;
    self->f88 = -1;
    FUN_00188e30(self, pos);
    FUN_00181ce8(self);
    m = FUN_00279090(D_006C7400);
    ((SetFn)VENT(m, 0x50)->f)((char *)m + VENT(m, 0x50)->d, 0.0f);
    FUN_00188fd0(self, FUN_00188fc8(self) | (((s64)0x8000 << 24) | 0x1000));
    return self;
}
