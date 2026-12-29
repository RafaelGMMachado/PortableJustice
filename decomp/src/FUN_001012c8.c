/* Hypothesis: script function FUN_001012c8 returns the shortest distance from any active player to
   the object named by the argument. */
#include "../include/function_names.h"
#include "../include/common.h"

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

typedef struct Args {
    s32 f0;
    s32 f4;
} Args;

typedef struct Str {
    char buf[0x110];
} Str;

extern Player D_006C2D60[];
extern s32 D_003FABE0[2];
extern s32 D_003FABCC;
extern void FUN_0019d198(Str *, void *, s32);
extern char *FUN_0019d240(Str *);
extern Obj *FUN_00184158(char *);
extern f32 sqrtf(f32);

static inline void *vcall(Obj *o, s32 n)
{
    return o->vt[n].f((char *)o + o->vt[n].d);
}

static inline f32 dist(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

s32 script_closestPlayerDist(void *vm, Args *args)
{
    Str name;
    Obj *target;
    f32 best = 100000.0f;
    s32 i;

    FUN_0019d198(&name, vm, args->f4);
    target = FUN_00184158(FUN_0019d240(&name));
    for (i = 0; i < D_003FABCC; i++) {
        Obj *o = D_006C2D60[D_003FABE0[i]].obj;

        if (o != 0) {
            V3 a = *(V3 *)vcall(o, 1);
            V3 b = *(V3 *)vcall(target, 1);
            f32 d = dist(&a, &b);

            if (d < best) {
                best = d;
            }
        }
    }
    return (s32)best;
}
