#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *f;
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef void *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);
typedef void (*SetFn)(void *, s32);

typedef struct Obj {
    s32 f0;
    void *h;       /* 0x04 */
    char *vt;      /* 0x08 */
    u8 padC[0xC];
    u8 f18[0x30];  /* 0x18 */
    u8 f48[4];     /* 0x48 */
} Obj;

extern char D_003B50A8[];
extern Base *handle_target(void **);
extern void FUN_00108510(void *, s32);
extern void StandardModel_destroy(void *, s32);
extern void Effect_destroy(Obj *, s32);
extern void FUN_0017b3b0(Obj *);

static inline Base *comp_get(Base *o)
{
    VEnt *e = &o->vt[38];
    return (Base *)((GetFn)e->f)((u8 *)o + e->d);
}

static inline s32 comp_flags(Base *o)
{
    VEnt *e = &o->vt[4];
    return ((IntFn)e->f)((u8 *)o + e->d);
}

static inline void comp_restore(Base *c, void **h)
{
    VEnt *e = &c->vt[3];
    u8 *p = (u8 *)c + e->d;
    ((SetFn)e->f)(p, comp_flags(comp_get(handle_target(h))) & 0xFE);
}

void EffectFunctionallyStunned_destroy(Obj *self, s32 flags)
{
    self->vt = D_003B50A8;
    comp_restore(comp_get(handle_target(&self->h)), &self->h);
    FUN_00108510(self->f48, 2);
    StandardModel_destroy(self->f18, 2);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
