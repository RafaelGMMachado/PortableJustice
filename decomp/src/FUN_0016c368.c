#include "../include/function_names.h"
extern char D_003CFA50[];
extern int D_003F736C;
extern int D_003F7AE0;
extern void debug_print(int, char *, ...);
extern int FUN_0017c778(int);
extern void *HUDCounterMessage_construct(int);
extern void FUN_0016b8c8(void *, int);
extern void FUN_0016bf70(void *, int);
extern void FUN_0016bf68(void *, int);
extern void FUN_00170650(int, void *);

void *FUN_0016c368(int a, int b, int c)
{
    void *o;
    debug_print(0x800000, D_003CFA50, a, b, c, D_003F736C);
    o = HUDCounterMessage_construct(FUN_0017c778(0x7B4));
    FUN_0016b8c8(o, a);
    FUN_0016bf70(o, b);
    FUN_0016bf68(o, c);
    FUN_00170650(D_003F7AE0, o);
    return o;
}
