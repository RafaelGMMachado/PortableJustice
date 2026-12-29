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
    VEnt *vt;
    char pad4[0x94 - 4];
    s32 step;
    s32 next;
    f32 target;
    f32 speed;
    f32 current;
} Self;

extern char D_003EB150[];
extern char D_003EB270[];
extern void *lump_get_entry(void *, void *, s32);
extern s32 FUN_00106a88(f32, void *, void *, s32);

static inline void *vcall(Base *o, s32 n)
{
    return o->vt[n].f((char *)o + o->vt[n].d);
}

/* Calcula a velocidade (90 quadros) e toca a animacao de movimento. */
void FUN_003101d8(Self *self)
{
    void *anim;
    void *c;

    self->speed = (self->target - self->current) / 90.0f;
    anim = lump_get_entry(D_003EB150, D_003EB270, 1);
    c = vcall((Base *)vcall((Base *)vcall((Base *)self, 36), 8), 11);
    FUN_00106a88(0.0f, c, anim, 6);
    self->step = 0;
    self->next = 2;
}
