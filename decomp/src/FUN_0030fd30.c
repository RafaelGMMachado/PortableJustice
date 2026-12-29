#include "../include/function_names.h"
typedef short s16;
typedef int s32;
typedef float f32;
typedef int s64 __attribute__((mode(DI)));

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
    char pad9C[0xB8 - 0x9C];
    s32 active;
    s32 time;
} Self;

extern char D_003EB150[];
extern char D_003EB1E0[];
extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern void *lump_get_entry(void *, void *, s32);
extern s32 FUN_00106a88(f32, void *, void *, s32);

static inline void *vcall(Base *o, s32 n)
{
    return o->vt[n].f((char *)o + o->vt[n].d);
}

/* Liga o bit 9, zera o estado e toca a animacao de abertura. */
void FUN_0030fd30(Self *self)
{
    void *anim;
    void *c;

    FUN_00188fd0(self, actor_get_flags(self) | 0x200);
    self->step = 0;
    self->next = 0;
    anim = lump_get_entry(D_003EB150, D_003EB1E0, 1);
    c = vcall((Base *)vcall((Base *)vcall((Base *)self, 36), 8), 11);
    FUN_00106a88(0.0f, c, anim, 3);
    self->time = 0;
    self->active = 1;
}
