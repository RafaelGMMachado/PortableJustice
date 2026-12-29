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

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Self {
    s32 time;      /* 0x00 */
    void *h;       /* 0x04 */
    s32 f08;       /* 0x08 */
    s32 high;      /* 0x0C */
    s32 slot;      /* 0x10 */
} Self;

extern char D_003E9C78[];
extern char D_003E9E28[];
extern char D_003E9E38[];
extern f32 D_003FBDD8;
extern s32 D_003F736C;
extern void handle_set(void *, void *);
extern void *handle_target(void *);
extern void list_free_all(void *);
extern void *lump_get_entry(void *, void *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
extern void FUN_001a5b60(void *, void *);

static inline void *vcall(Base *o, s32 n)
{
    return o->vt[n].f((u8 *)o + o->vt[n].d);
}

static inline void h_init(Handle *h, Handle *src)
{
    h->p = 0;
    handle_set(h, handle_target(src));
}

void GuardianAttackState_GatlinAttack_v2(Self *self, Base *actor)
{
    Handle target;
    V3 *a;
    V3 *b;
    void *res;
    void *c;
    char *name;

    h_init(&target, (Handle *)((u8 *)actor + 0x470));
    a = (V3 *)vcall((Base *)handle_target(&target), 1);
    b = (V3 *)vcall(actor, 1);
    self->high = a->z - b->z >= D_003FBDD8;
    self->slot = 0;
    if (self->high) name = D_003E9E28; else name = D_003E9E38;
    res = lump_get_entry(D_003E9C78, name, 1);
    c = vcall((Base *)vcall((Base *)vcall(actor, 36), 8), 11);
    FUN_00106a88(0.1f, c, res, 0x804);
    self->time = D_003F736C + FUN_001085f8(res);
    if (self->high) {
        FUN_001a5b60((u8 *)actor + 0x1D8, actor);
    }
    list_free_all(&target);
}
