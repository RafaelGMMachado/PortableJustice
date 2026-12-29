#include "../include/function_names.h"
extern char D_003B8BC8[];
extern char D_003D9780[];
extern volatile int D_003F736C;
typedef struct { int x0, x4; char *volatile vt; int pad[4]; int x1C; } Obj;
extern void debug_print(int, char *, int, int);
extern void Effect_destroy(Obj *, int);
extern void FUN_0017b3b0(Obj *);

void Power_Buff_destroy(Obj *o, int flags)
{
    o->vt = D_003B8BC8;
    debug_print(0x40, D_003D9780, o->x1C, D_003F736C);
    Effect_destroy(o, 0);
    if (flags & 1)
        FUN_0017b3b0(o);
}
