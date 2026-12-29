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
    s32 f0C;       /* 0x0C */
    void *res;     /* 0x10 */
    s32 slot;      /* 0x14 */
    char *list;    /* 0x18 */
    s32 idx;       /* 0x1C */
    s32 count;     /* 0x20 */
} Self;

extern char D_003E9C78[];
extern s32 D_003F736C;
extern void *lump_get_entry(void *, void *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
extern s32 FUN_00108660(void *, s32, f32);

static inline void *vcall(Base *o, s32 n)
{
    return o->vt[n].f((u8 *)o + o->vt[n].d);
}

void FUN_00306fe8(Self *self, Base *actor, void *name)
{
    void *c;

    self->res = lump_get_entry(D_003E9C78, name, 1);
    self->slot = 0;
    if (self->count > 0) {
        char *e = self->list + self->idx++ * 0x1C;
        self->slot = FUN_00108660(self->res, 3, *(f32 *)(e + 0x20));
    }
    self->time = D_003F736C + FUN_001085f8(self->res);
    c = vcall((Base *)vcall((Base *)vcall(actor, 36), 8), 11);
    FUN_00106a88(0.1f, c, self->res, 0x804);
}
