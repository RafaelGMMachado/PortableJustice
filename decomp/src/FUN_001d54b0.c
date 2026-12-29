#include "../include/function_names.h"
extern int D_003F736C;
extern void FUN_001c8be8(char *, float);
typedef struct { char *p; int x4; int x8; } Obj;
typedef struct { char pad[0x72C]; int items[22]; int cur; char pad2[4]; int x78C; } Inner;

void PlayerStateGetUp_v3(Obj *o)
{
    FUN_001c8be8(o->p, 1.0f);
    if (D_003F736C >= o->x8) {
        Inner *p = (Inner *)o->p;
        int it = p->items[p->cur];
        int t = *(int *)(it + 0xC);
        int delta = *(short *)(t + 0x28);
        t = *(int *)(t + 0x2C);
        if (((int (*)())t)(it + delta, 0))
            p->x78C = 0;
    }
}
