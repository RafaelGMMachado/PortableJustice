#include "../include/function_names.h"
extern char D_003D97A0[];
extern int D_003F736C;
typedef struct { char pad[0x18]; char x18; int x1C; } Obj;
extern void debug_print(int, char *, int, int, int, int);

int FUN_001e68d8(Obj *o, unsigned char k)
{
    int r;
    if ((unsigned)(k - 1) < 5) {
        o->x18 = k;
        r = 1;
    } else {
        debug_print(0x1000, D_003D97A0, o->x1C, k, 5, D_003F736C);
        r = 0;
    }
    return r;
}
