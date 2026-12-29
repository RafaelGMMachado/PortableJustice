#include "../include/function_names.h"
extern void HUDMessage_v10(char *);
extern void FUN_0016bef0(char *);
extern void FUN_0016c418(char *, int);

void HUDCounterMessage_v10(char *o)
{
    HUDMessage_v10(o);
    if (*(int *)(o + 0x758) == 0)
        FUN_0016bef0(o);
    FUN_0016c418(o, 0);
}
