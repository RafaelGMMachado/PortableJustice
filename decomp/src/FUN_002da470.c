/* Hypothesis: FUN_002da470(self) is a one-time trigger: when both players have x < 580 it spawns
   an object, applies damage around it (FUN_00163408) and an effect at its position. */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Player {
    char pad0[0x6C];
    Obj *obj;                  /* 0x6C */
    char pad70[0xB8 - 0x70];
} Player;

typedef struct Self {
    char pad0[0x4D8];
    s32 timer;                 /* 0x4D8 */
} Self;

typedef struct Handle {
    Obj *o;
    s32 pad[3];
} Handle;

extern Player D_006C2D60[];
extern char D_003E7860[];
extern void FUN_00184458(char *, Obj **, s32);
extern s32 FUN_00163408(f32, f32, Obj *, Obj *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_00155c80(BYREF(V3), f32, void *, void *, void *, s32);
extern void FUN_002df3f0(Self *, s32);

static inline void *vcall(Obj *o, s32 n)
{
    return o->vt[n].f((char *)o + o->vt[n].d);
}

static inline s32 near_player(s32 i)
{
    s32 r = 0;
    Obj *o = D_006C2D60[i].obj;

    if (o != 0 && ((V3 *)vcall(o, 1))->x < 580.0f) {
        r = 1;
    }
    return r;
}

void FUN_002da470(Self *self)
{
    s32 a = near_player(0);
    s32 b = near_player(1);

    if (a != 0 && b != 0 && self->timer < 0) {
        Handle h;
        Obj *o;
        V3 pos;

        self->timer = 0;
        FUN_00184458(D_003E7860, &h.o, 2);
        o = h.o;
        FUN_00163408(500.0f, 500.0f, o, 0, 0x2000000, 0, 0, 0, 0);
        pos = *(V3 *)vcall(o, 1);
        FUN_00155c80(BYREF_ARG(pos), 100.0f, 0, 0, 0, 0);
        FUN_002df3f0(self, 1);
    }
}
