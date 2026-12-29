/* Cria o efeito D_003F9C80 e o prende ao ponto obtido do ator dono. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *(*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

extern char D_003F9C80[];
extern char D_003E9190[];
extern void *lump_get_entry(void *, void *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_002fe270(void);

void TheKeyStateDeath_v1(Obj **self)
{
    void *res = lump_get_entry(D_003F9C80, D_003E9190, 1);
    Obj *a = *self;
    VEnt *e = &a->vt[36];
    Obj *b = (Obj *)e->fn((char *)a + e->delta);
    VEnt *f = &b->vt[8];
    Obj *c = (Obj *)f->fn((char *)b + f->delta);
    VEnt *g = &c->vt[11];

    FUN_00106a88(0.1f, g->fn((char *)c + g->delta), res, 6);
    FUN_002fe270();
}
