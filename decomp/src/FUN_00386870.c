#include "../include/function_names.h"
asm(".extern D_003FC118, 8");
extern char D_006EA350[];
extern char D_003CFF50[];
extern char D_003FC118[8];
extern void HUDMessage_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *HUDPauseMessage_type(void)
{
    if (*(int *)D_006EA350 == 0) {
        HUDMessage_type();
        __si_type_info_construct(D_006EA350, D_003CFF50, D_003FC118);
    }
    return D_006EA350;
}
