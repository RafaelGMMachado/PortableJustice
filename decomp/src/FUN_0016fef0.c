#include "../include/function_names.h"
#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Mode 0, restart the timer and log. */
extern int D_003F736C;
extern void FUN_0016fe88(void *, int);
extern void HUDMessage_v18(void *);

void HUDTimerMessage_v18(char *o)
{
    FUN_0016fe88(o, 0);
    FLD(int, o, 0x650) = D_003F736C;
    HUDMessage_v18(o);
}
