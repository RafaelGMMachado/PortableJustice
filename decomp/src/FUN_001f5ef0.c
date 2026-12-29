#include "../include/function_names.h"
typedef unsigned char u8;
typedef struct O { u8 f0; char pad[7]; int f8; int fc; char *f10; } O;
extern int FUN_001f5ea8(O *, int);
extern void debug_print(int, char *, ...);
extern char D_003DA2E0[];
extern char D_003DA358[];
extern char D_003DA370[];
extern struct { int t; } D_003F736C;

int FUN_001f5ef0(O *o, u8 c, char *p, int v)
{
    if (FUN_001f5ea8(o, c) == 0) {
        debug_print(0x1000, D_003DA2E0, p ? p : D_003DA358, c, D_003F736C.t);
        return 0;
    }
    debug_print(0x40, D_003DA370, p ? p : D_003DA358, c, D_003F736C.t);
    o->f0 = c;
    o->fc = v;
    o->f10 = p;
    o->f8 = D_003F736C.t;
    return 1;
}
