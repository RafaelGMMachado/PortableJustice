/* Mode 1, then log both objects. */
#include "../include/function_names.h"
extern void FUN_0016fe88(void *, int);
extern void HUDMessage_v17(void *, void *);

void HUDTimerMessage_v17(void *a, void *b)
{
    FUN_0016fe88(a, 1);
    HUDMessage_v17(a, b);
}
