#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Actor Actor;

typedef struct Obj {
    void *vt;
    char pad4[0x114];
    s32 f118;
    s32 f11C;
    s32 f120;
    f32 f124;
    f32 f128;
    s32 f12C;
    s32 f130;
    V3 f134;
    s32 f140;
} Obj;

extern char D_003C1A90[];
extern const f32 D_003F9970[];
extern void Breakable_construct(Obj *, Actor *, V3 *, s32);
extern void FUN_00181ce8(Obj *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);

static inline void V3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

Obj *BreakableBarrel_construct(Obj *self, Actor *actor, V3 *pos, s32 arg3)
{
    V3 p = *pos;

    Breakable_construct(self, actor, &p, arg3);
    self->vt = D_003C1A90;
    self->f11C = 1;
    self->f124 = D_003F9970[0];
    self->f128 = 1000.0f;
    self->f118 = 0;
    self->f120 = 0;
    self->f12C = 0;
    self->f130 = 0;
    V3_zero(&self->f134);
    self->f140 = 0;
    FUN_00181ce8(self);
    FUN_00188fd0(self, actor_get_flags(self) & ~(s64)0x400);
    return self;
}
