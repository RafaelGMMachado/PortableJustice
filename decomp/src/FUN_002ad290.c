#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Actor Actor;

typedef struct Obj {
    void *vt;
} Obj;

extern char D_003C1608[];
extern void FUN_0026bb60(Obj *, Actor *, V3 *);
extern s64 FUN_00188fc8(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern void FUN_00188f60(Obj *, s32);

Obj *FUN_002ad290(Obj *self, Actor *actor, V3 *pos)
{
    V3 p = *pos;

    FUN_0026bb60(self, actor, &p);
    self->vt = D_003C1608;
    FUN_00188fd0(self, FUN_00188fc8(self) | ((s64)0x8800 << 26));
    FUN_00188f60(self, 0);
    return self;
}
