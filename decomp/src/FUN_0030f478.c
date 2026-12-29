#include "../include/function_names.h"
asm(".extern D_003F736C, 4");

typedef signed char s8;
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
    char pad4[0x5A - 4];
    s8 state;
} Obj;

typedef struct Self {
    Obj *obj;
    s32 pad4;
    s32 until;
} Self;

extern s32 D_003F736C;
extern char D_003EB020[];
extern char D_003EB030[];
extern void *lump_get_entry(void *, void *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);

/* Se o objeto nao esta no estado 4, marca o prazo e toca o efeito nele. */
void WMLeaderStateShocked_v1(Self *self)
{
    void *snd;
    Obj *o;
    Obj *a;
    Obj *b;
    void *c;

    if (self->obj->state != 4) {
        self->until = D_003F736C + 0xB4;
        snd = lump_get_entry(D_003EB020, D_003EB030, 1);
        o = self->obj;
        a = o->vt[36].fn((char *)o + o->vt[36].d);
        b = a->vt[8].fn((char *)a + a->vt[8].d);
        c = b->vt[11].fn((char *)b + b->vt[11].d);
        FUN_00106a88(0.2f, c, snd, 1);
    }
}
