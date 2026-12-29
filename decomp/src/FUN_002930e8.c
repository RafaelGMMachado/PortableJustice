#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *f;
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef struct In {
    char pad[8];
    f32 f8;
} In;

typedef struct Self {
    char pad[4];
    In *p4;                 /* 0x04 */
    u32 flags;              /* 0x08 */
} Self;

extern char D_003F9848[];
extern s32 FUN_001acb98(void *, void *);
extern void FUN_001acd30(void *, void *, void *);
#ifdef __mips__
extern void FUN_00163408(void *, void *, f32, f32, s32, s32, s32, s32, s32);
#else
extern void FUN_00163408(f32, f32, void *, void *, s32, s32, s32, s32, s32);
#endif
extern void FUN_001ad6f8(void *, s32, s32, void *, void *, s32, f32);
extern void handle_set(void *, void *);
extern void *handle_target(void *);
extern void list_free_all(void *);

static inline void *vcall(Base *o, s32 n)
{
    return ((void *(*)(void *))o->vt[n].f)((char *)o + o->vt[n].d);
}

void RapidFireEffect_v6(Self *self, char *other, Base *actor, s32 a3, s32 t0)
{
    void *h[1];
    void *p;
    void *a;
    void *b;
    void *c;
    s32 fl;

    a = vcall(actor, 1);
    b = vcall(actor, 11);
    c = vcall(actor, 13);
    FUN_001ad6f8(a, 6, 1, b, c, 0, 10.0f);
    h[0] = 0;
    handle_set(h, handle_target(other + 0x5C));
    p = handle_target(h);
    list_free_all(h);
    fl = 0x4000000;
    if (p && FUN_001acb98(p, D_003F9848))
        fl = 0x4000100;
#ifdef __mips__
    FUN_00163408(actor, other, self->p4->f8, self->p4->f8, (self->flags & 0x100) ? (fl | 0x800) : fl, 0, a3, t0, 0);
#else
    FUN_00163408(self->p4->f8, self->p4->f8, actor, other, (self->flags & 0x100) ? (fl | 0x800) : fl, 0, a3, t0, 0);
#endif
    if (p)
        FUN_001acd30(actor, p, D_003F9848);
}
