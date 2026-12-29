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

typedef struct In2905d0 {
    char pad[8];
    f32 f8;
} In2905d0;

typedef struct Self {
    char pad[4];
    In2905d0 *p4;
    u32 f8;
} Self;

extern char D_003E4758[];
extern s32 FUN_001acb98(void *, void *);
extern void FUN_001acd30(Obj *, void *, void *);
extern u64 actor_get_flags(Obj *);
extern void FUN_00163408(f32, f32, Obj *, char *, s32, s32, s32, s32, s32);
extern void FUN_001adf40(void *, void *, void *, s32, s32, f32);
extern void handle_set(void *, void *);
extern void *handle_target(void *);
extern void list_free_all(void *);

static inline void *vcall(Obj *o, s32 n)
{
    return o->vt[n].f((char *)o + o->vt[n].d);
}

void BatarangEffect_v6(Self *self, char *owner, Obj *target, s32 a3, s32 t0)
{
    void *h[1];
    void *p;
    s32 fl;
    f32 dmg;
    void *pos;
    void *dir;

    h[0] = 0;
    handle_set(h, handle_target(owner + 0x5C));
    p = handle_target(h);
    list_free_all(h);
    fl = 0x8000000;
    if (FUN_001acb98(p, D_003E4758))
        fl = 0x8000100;
    FUN_001acd30(target, p, D_003E4758);
    if (self->f8 & 0x100)
        fl |= 0x800;
    dmg = self->p4->f8;
    if (actor_get_flags(target) & (0x8000ULL << 23))
        dmg *= 0.5f;
    FUN_00163408(dmg, dmg, target, owner, fl, 0, a3, t0, 0);
    pos = vcall(target, 1);
    dir = vcall(target, 11);
    FUN_001adf40(pos, dir, vcall(target, 9), 0, 0, 6.0f);
}
