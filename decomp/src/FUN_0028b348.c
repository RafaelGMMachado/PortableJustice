/* Hypothesis: FUN_0028b348(self, owner, target, a3, t0) applies a hit on target: spawns an impact
   effect, deals the damage (FUN_00163408) and notifies the owner's held object. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct In28b348 {
    char pad[8];
    f32 f8;
} In28b348;

typedef struct Self {
    char pad[4];
    In28b348 *p4;
    u32 f8;
} Self;

extern char D_003F9808[];
extern s32 FUN_001acb98(void *, void *);
extern void FUN_001acd30(Obj *, void *, void *);
extern void FUN_00163408(f32, f32, Obj *, char *, s32, s32, s32, s32, s32);
extern void handle_set(void *, void *);
extern void *handle_target(void *);
extern void list_free_all(void *);
extern void FUN_001ad6f8(void *, s32, s32, void *, void *, u32, f32);

static inline void *vcall(Obj *o, s32 n)
{
    return o->vt[n].f((char *)o + o->vt[n].d);
}

void NormalArrowEffect_v6(Self *self, char *owner, Obj *target, s32 a3, s32 t0)
{
    void *h[1];
    void *p;
    s32 fl;
    void *pos;
    void *dir;

    h[0] = 0;
    handle_set(h, handle_target(owner + 0x5C));
    p = handle_target(h);
    list_free_all(h);
    fl = 0x4000000;
    if (p != 0 && FUN_001acb98(p, D_003F9808)) {
        fl = 0x4000100;
    }
    if (self->f8 & 0x100) {
        fl |= 0x800;
    }
    pos = vcall(target, 1);
    dir = vcall(target, 11);
    FUN_001ad6f8(pos, 6, 1, dir, vcall(target, 13), 0, 10.0f);
    FUN_00163408(self->p4->f8, self->p4->f8, target, owner, fl, 0, a3, t0, 0);
    if (p != 0) {
        FUN_001acd30(target, p, D_003F9808);
    }
}
