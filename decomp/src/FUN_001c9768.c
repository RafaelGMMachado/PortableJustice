#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *f;
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef struct Actor {
    char pad[0x378];
    VEnt *vt;               /* 0x378 */
} Actor;

typedef struct Self {
    VEnt *vt;
    char pad4[0x368 - 4];
    s32 player;             /* 0x368 */
} Self;

typedef struct Slot {
    s32 id;
    s32 f4;
} Slot;

typedef struct Player {
    char pad0[0x8C];
    Slot slot[5];           /* 0x8C */
    char padB4[4];
} Player;

extern Player D_006C2D60[];
typedef struct Row { Slot s[23]; } Row;
extern Row D_006C2DEC[];
extern s32 D_003F7F60;
extern char D_003D78E0[];
extern Actor *FUN_0019f950(s32 id);
extern s32 FUN_001aa6d0(Player *p, void *out);
extern void debug_print(s32 level, char *fmt, ...);

static inline s32 pick(s32 n, u32 m)
{
    s32 v = D_003F7F60;

    if ((u32)(v - 1) > m)
        v = n;
    return v;
}

Actor *FUN_001c9768(Self *self, s32 slot)
{
    Actor *a;
    s32 n;

    a = FUN_0019f950((D_006C2DEC + self->player)->s[slot].id);
    if (a == 0) {
        debug_print(0x1000, D_003D78E0, slot);
        return 0;
    }
    n = FUN_001aa6d0((Player *)((char *)D_006C2DEC - 0x8C) + self->player, (char *)a + 0x100);
    if (n <= 0)
        return 0;
    if (((s32 (*)(void *, void *, s32))a->vt[3].f)((char *)a + a->vt[3].d, self, pick(n, 4))) {
        VEnt *e = &a->vt[5];
        char *o = (char *)a + e->d;
        s32 count = pick(n, 4);
        void *x = ((void *(*)(void *))self->vt[1].f)((char *)self + self->vt[1].d);
        void *y = ((void *(*)(void *))self->vt[3].f)((char *)self + self->vt[3].d);

        ((s32 (*)(void *, s32, void *, void *, void *))e->f)(o, count, self, x, y);
        return a;
    }
    return 0;
}
