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

typedef struct Child {
    s32 f0;
    s32 f4;
    VEnt *vt;      /* 0x8 */
} Child;

typedef void *(*GetFn)(void *);
typedef void *(*QueryFn)(void *, s32);
typedef void (*DelFn)(void *, s32);

typedef struct Obj {
    VEnt *vt;          /* 0x0 */
    u8 pad4[0x4A8];
    s32 prev;          /* 0x4AC */
    s32 state;         /* 0x4B0 */
    u8 pad4B4[4];
    s32 timer;         /* 0x4B8 */
    u8 pad4BC[0x10];
    s32 f4CC;          /* 0x4CC */
} Obj;

asm(".extern D_003F9E38, 4");
extern f32 D_003F9E38;
extern char D_003EB5A8[];
extern s32 EffectFunctionallyStunned_type(void);
extern void FUN_002cae10(Obj *, char *);

static inline Base *comp_get(Obj *o)
{
    VEnt *e = &o->vt[42];
    return (Base *)((GetFn)e->f)((u8 *)o + e->d);
}

static inline void *comp_query(Base *c)
{
    VEnt *e = &c->vt[4];
    u8 *p = (u8 *)c + e->d;
    return ((QueryFn)e->f)(p, EffectFunctionallyStunned_type());
}

static inline void child_delete(Child *c)
{
    if (c) {
        VEnt *e = &c->vt[21];
        ((DelFn)e->f)((u8 *)c + e->d, 3);
    }
}

void FUN_00315018(Obj *self)
{
    if (self->timer >= 180 && self->timer % 120 == 0) {
        child_delete((Child *)comp_query(comp_get(self)));
        FUN_002cae10(self, D_003EB5A8);
        self->prev = self->state;
        self->state = 4;
        self->timer = 0;
        self->f4CC = 0;
        D_003F9E38 = 0.03f;
    }
}
