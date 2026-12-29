#include "../include/function_names.h"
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
extern void GameObject_construct_00188550(Obj *, char *, V3 *, s32);
extern void StandardModel_construct_002bf378(char *);
extern void GameObject_v2(Obj *, V3 *);
extern void FUN_00181ce8(Obj *);
extern Mgr *DummyActor_v41(char *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);

typedef void (*SetFn)(void *, f32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

Obj *CylindricalForceField_construct(Obj *self, V3 *pos)
{
    V3 p = *pos;
    Mgr *m;

    GameObject_construct_00188550(self, D_003F9900, &p, 0);
    self->vt = D_003C1EF8;
    StandardModel_construct_002bf378(self->f58);
    self->f8C = 0;
    self->f90 = 0;
    self->f88 = -1;
    GameObject_v2(self, pos);
    FUN_00181ce8(self);
    m = DummyActor_v41(D_006C7400);
    ((SetFn)VENT(m, 0x50)->f)((char *)m + VENT(m, 0x50)->d, 0.0f);
    FUN_00188fd0(self, actor_get_flags(self) | (((s64)0x8000 << 24) | 0x1000));
    return self;
}
