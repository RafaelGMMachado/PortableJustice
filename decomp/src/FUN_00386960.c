#include "../include/function_names.h"
asm(".extern D_003FC118, 8");
extern char D_006EA380[];
extern char D_003CFF90[];
extern char D_003FC118[8];
extern void HUDMessage_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *HUDTimerMessage_type(void)
{
    if (*(int *)D_006EA380 == 0) {
        HUDMessage_type();
        __si_type_info_construct(D_006EA380, D_003CFF90, D_003FC118);
    }
    return D_006EA380;
}
