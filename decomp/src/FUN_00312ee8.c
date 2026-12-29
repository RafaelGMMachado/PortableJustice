#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F9DF0, 4");
asm(".extern D_003F9E18, 4");
asm(".extern D_003F9E38, 4");

typedef struct VEnt {
    s16 delta;
    s16 index;
    void *fn;
} VEnt;

typedef struct Vec312ee8 {
    f32 x;
    f32 y;
    f32 z;
} Vec312ee8;

typedef struct Sub312ee8 {
    VEnt *vtable;
} Sub312ee8;

typedef struct Obj312ee8 {
    void *vtable;
    char pad4[0x424];
    Sub312ee8 unk428;
    char pad42C[0x5C];
    s32 unk488;
    s32 unk48C;
    s32 unk490;
    s32 unk494;
    s32 unk498;
    s32 unk49C;
    s32 unk4A0;
    s32 unk4A4;
    s32 unk4A8;
    s32 unk4AC;
    s32 unk4B0;
    s32 unk4B4;
    s32 unk4B8;
    s32 unk4BC;
    s32 unk4C0;
    s32 unk4C4;
    s32 unk4C8;
    s32 unk4CC;
    Vec312ee8 unk4D0;
    void *unk4DC;
    char unk4E0[4];
} Obj312ee8;

extern char D_003C6980[];
typedef union Tune312ee8 {
    s32 v;
    f32 f;
} Tune312ee8;
extern Tune312ee8 D_003F9DF0;
extern f32 D_003F9E18;
extern Tune312ee8 D_003F9E38;

extern void *ScriptActor_construct(Obj312ee8 *, const char *, BYREF(Vec312ee8), s16, void *);
extern void *FUN_00310a40(void *);
extern void *FUN_0017c778(s32);
extern void *Power_GlowOscillator_construct(void *, Obj312ee8 *, s32, s32, s32, s32, s32, f32);
extern void FUN_00181ce8(Obj312ee8 *);
extern void FUN_0013bc30(Obj312ee8 *, s32, s32, s32);

static inline void vec_set(Vec312ee8 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 get_value(Sub312ee8 *p) {
    VEnt *e = &p->vtable[9];

    return ((f32 (*)(void *)) e->fn)((char *) p + e->delta);
}

Obj312ee8 *boss_Doomsday_construct(Obj312ee8 *self, const char *name, BYREF_PARAM(Vec312ee8, pos), s16 angle, void *owner) { BYREF_LOCAL(Vec312ee8, pos)
    ScriptActor_construct(self, name, BYREF_ARG(pos), angle, owner);
    self->vtable = D_003C6980;
    self->unk488 = 1;
    self->unk48C = 0;
    self->unk490 = 0;
    self->unk494 = 0;
    self->unk498 = 0;
    self->unk49C = 0;
    self->unk4A0 = 0;
    self->unk4A4 = 0;
    self->unk4A8 = 0;
    self->unk4AC = -1;
    self->unk4B0 = -1;
    self->unk4B4 = -1;
    self->unk4B8 = 0;
    self->unk4BC = -1;
    self->unk4C0 = 0;
    self->unk4C4 = 0;
    self->unk4C8 = -1;
    self->unk4CC = 0;
    FUN_00310a40(self->unk4E0);
    self->unk4D0.x = self->unk4D0.y = self->unk4D0.z = 0.0f;
    self->unk4DC = Power_GlowOscillator_construct(FUN_0017c778(0x34), self, 0x200DC00, 10, 50, 1, 1, 2.2f);
    D_003F9DF0.v = 0x12E;
    D_003F9E38.f = 0.03f;
    D_003F9E18 = get_value(&self->unk428) * 0.08f;
    FUN_00181ce8(self);
    FUN_0013bc30(self, 1, 0, 1);
    return self;
}
