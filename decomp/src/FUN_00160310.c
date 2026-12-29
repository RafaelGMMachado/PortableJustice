#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 {
    s32 x, y, z;
} V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    V3 *(*f)(void *);
} VEnt;

typedef struct Actor {
    VEnt *vt;
} Actor;

typedef struct Player {
    char pad0[0x6C];
    Actor *actor; /* 0x6C */
    char pad70[0x48];
} Player;

extern char D_003F7D52;
extern s32 D_003F85F8;
extern Player D_006C2D60[];
extern s32 FUN_0010a8b0(void *);
extern u8 D_003F7D91;
extern void *D_003FABF8;
extern s8 D_003FAF64;
extern V3 D_005CE810[];

static inline V3 *vcall(Actor *o, s32 n)
{
    return o->vt[n].f((u8 *)o + o->vt[n].d);
}

void task_gameSetObjectVis(void)
{
    s32 i;

    D_003F7D91 = FUN_0010a8b0(D_003FABF8);
    if (D_003F7D52 != 0) {
        D_003F7D91 = 0;
    }
    D_003FAF64 = 0;
    for (i = 0; i < D_003F85F8; i++) {
        Actor *a = D_006C2D60[i].actor;

        if (a != 0) {
            D_005CE810[D_003FAF64++] = *vcall(a, 1);
        }
    }
}
