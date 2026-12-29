#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef struct Self {
    s32 time;      /* 0x00 */
    void *h;       /* 0x04 */
    s32 f08;       /* 0x08 */
    s32 slot;      /* 0x0C */
    void *res;     /* 0x10 */
    s32 step;      /* 0x14 */
    s32 f18;       /* 0x18 */
    s32 f1C;       /* 0x1C */
} Self;

extern char D_003F9D08[];
extern char D_003E98B8[];
extern const f32 D_003F9DC0[2];
extern s32 D_003F736C;
extern void handle_set(void **, void *);
extern void *lump_get_entry(void *, void *, s32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern s32 FUN_001085f8(void *);
extern s32 FUN_00108660(void *, s32, f32);

static inline void *vcall(Base *o, s32 n)
{
    return o->vt[n].f((u8 *)o + o->vt[n].d);
}

void TheKeyStateAttack_RapidFireAttack_v2(Self *self, Base *actor)
{
    void *c;

    self->res = 0;
    handle_set(&self->h, 0);
    self->time = 0;
    self->step = 0;
    self->f18 = 0;
    self->f1C = -1;
    self->res = lump_get_entry(D_003F9D08, D_003E98B8, 1);
    c = vcall((Base *)vcall((Base *)vcall(actor, 36), 8), 11);
    FUN_00106938(c, self->res, 0x800, 0.2f, 0.2f);
    self->time = D_003F736C + FUN_001085f8(self->res);
    self->slot = FUN_00108660(self->res, 3, 2.65f);
    *(int *)((char *)actor + 0x510) = 1;
}
