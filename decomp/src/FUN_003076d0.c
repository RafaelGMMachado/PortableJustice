#include "../include/function_names.h"
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef struct Self {
    s32 until;
    void *h;
    s32 f08;
    void *res;
} Self;

extern char D_003E9C78[];
extern char D_003E9E58[];
extern s32 D_003F736C;
extern void *lump_get_entry(void *, void *, s32);
extern s32 FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);

static inline void *vcall(Base *o, s32 n)
{
    return o->vt[n].f((char *)o + o->vt[n].d);
}

/* Carrega o som, toca no ator e marca quando ele termina. */
void GuardianAttackState_LauncherAttack_v2(Self *self, Base *actor)
{
    void *c;

    self->res = lump_get_entry(D_003E9C78, D_003E9E58, 1);
    c = vcall((Base *)vcall((Base *)vcall(actor, 36), 8), 11);
    FUN_00106a88(0.1f, c, self->res, 0x804);
    self->until = D_003F736C + FUN_001085f8(self->res);
}
