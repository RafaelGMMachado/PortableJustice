#include "../include/function_names.h"
struct vent { short delta; short index; void (*fn)(void *, int); };
extern void *FUN_0017c778(int);
extern char *HUDTipMessage_construct(void *);
extern void FUN_0016b8c8(char *, int);
extern void FUN_00170650(int, char *);
extern int D_003F7AE0;

char *FUN_0016ec38(int a, int b)
{
    char *o = HUDTipMessage_construct(FUN_0017c778(0x7CC));

    FUN_0016b8c8(o, a);
    (*(struct vent **)(o + 0x64C))[7].fn(o + (*(struct vent **)(o + 0x64C))[7].delta, b);
    FUN_00170650(D_003F7AE0, o);
    return o;
}
