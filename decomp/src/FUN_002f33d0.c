#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Target {
    VEntry *vt;
} Target;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Obj {
    VEntry *vt;
    char pad4[0x484];
    s32 state;
    s32 sub;
    char pad490[0x18];
    s32 f4A8;
    char pad4AC[0x1C];
    s32 f4C8;
    char pad4CC[0x8C];
    char f558[4];
} Obj;

typedef struct Lists {
    s32 *p[2];
} Lists;

extern Lists D_003F9C40[];
extern s32 D_003FBD40;
extern s32 D_003FBD3C;

extern void ScriptActor_v23(void *);
extern s64 actor_get_flags(void *);
extern void FUN_002f5f90(void *);
extern void *FUN_002ca6c8(void *);
extern void FUN_002cc798(void *);
extern s32 FUN_002cb710(f32);
extern void FUN_00184458(s32 *, void **, s32);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_00135ee8(void *, s32);
extern void FUN_001a5b60(void *, s32);
extern void FUN_001a5bd0(void *);
extern void FUN_002f6498(void *);
extern void FUN_002f6270(void *);
extern void FUN_002f3730(void *);
extern void FUN_002f3930(void *);
extern void FUN_002f3a50(void *);
extern void FUN_002f4388(void *);
extern void FUN_002f4a20(void *);
extern void FUN_002f5260(void *);
extern void FUN_002f5670(void *);
extern void FUN_002f5e88(void *);
extern void FUN_002f6010(void *);

typedef V3 *(*GetPosFn)(void *);
typedef Target *(*GetTargetFn)(void *);
typedef void (*SetF32Fn)(void *, f32);
typedef void (*SetPosFn)(void *, V3 *);
typedef void (*SetS32Fn)(void *, s32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))
#define VTHIS(o, off) ((char *)(o) + VENT(o, off)->d)
#define VCALL(T, o, off) ((T)VENT(o, off)->f)

void boss_QueenBee_v23(Obj *self)
{
    V3 pos;
    void *found[32];
    void *other;
    s32 i;
    s32 j;

    pos = *VCALL(GetPosFn, self, 0x8)(VTHIS(self, 0x8));
    if (self->f4A8 != 0) {
        Target *t = VCALL(GetTargetFn, self, 0x150)(VTHIS(self, 0x150));
        VCALL(SetF32Fn, t, 0x70)(VTHIS(t, 0x70), 1.0f);
    }
    ScriptActor_v23(self);
    if (self->f4C8 != 0) {
        VCALL(SetPosFn, self, 0x10)(VTHIS(self, 0x10), &pos);
        if (*(s64 *)&self->state != (((s64)0x8000 << 17) | 3)) {
            VCALL(SetS32Fn, self, 0x20)(VTHIS(self, 0x20), 0x7FFF);
        }
    }
    if ((actor_get_flags(self) & 0x800000) && self->state != 8) {
        FUN_002f5f90(self);
    }
    other = FUN_002ca6c8(self);
    if (other != 0 && (actor_get_flags(other) & 0x800000)) {
        FUN_002cc798(self);
    }
    if (self->state != 8) {
        Target *t = VCALL(GetTargetFn, self, 0x138)(VTHIS(self, 0x138));
        VCALL(SetS32Fn, t, 0x68)(VTHIS(t, 0x68), 0x300AADC);
    }
    if (FUN_002cb710(0.5f)) {
        Lists lists = D_003F9C40[0];

        for (i = 0; i < 2; i++) {
            FUN_00184458(lists.p[i], found, 32);
            for (j = 0; found[j] != 0; j++) {
                void *o = found[j];

                if (D_003FBD40 != 0) {
                    FUN_00163408(1000.0f, 1000.0f, o, 0, 0, 0, 0, 0, 0);
                }
                if (actor_get_flags(o) & 0x800000) {
                    FUN_00135ee8(o, 1);
                }
            }
        }
    }
    if (D_003FBD3C > 0) {
        FUN_001a5b60(self->f558, 0);
    } else {
        FUN_001a5bd0(self->f558);
    }
    FUN_002f6498(self);
    FUN_002f6270(self);
    switch (self->state) {
    case 0:
        FUN_002f3730(self);
        break;
    case 1:
        FUN_002f3930(self);
        break;
    case 2:
        FUN_002f3a50(self);
        break;
    case 3:
        FUN_002f4388(self);
        break;
    case 4:
        FUN_002f4a20(self);
        break;
    case 5:
        FUN_002f5260(self);
        break;
    case 6:
        FUN_002f5670(self);
        break;
    case 7:
        FUN_002f5e88(self);
        break;
    case 8:
        FUN_002f6010(self);
        break;
    }
}
