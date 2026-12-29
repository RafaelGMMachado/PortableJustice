#include "../include/function_names.h"
extern char D_003E4960[];
extern int D_003F736C;
extern short D_003FAD52;
extern int D_003F7874;
extern char D_003F7890;
extern void debug_print(int, char *, int);
extern void FUN_0016ba78(void *, float);

int FUN_00296080(void *o)
{
    debug_print(0x800000, D_003E4960, D_003F736C);
    FUN_0016ba78(o, 0.0f);
    D_003FAD52 = 0x78;
    D_003F7874 = 0;
    D_003F7890 = 0;
    return 1;
}
