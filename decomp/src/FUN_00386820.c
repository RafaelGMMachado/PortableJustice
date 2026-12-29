#include "../include/function_names.h"
asm(".extern D_003FC118, 8");
extern char D_006EA340[];
extern char D_003CFF38[];
extern char D_003FC118[8];
extern void HUDMessage_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *HUDCounterMessage_type(void)
{
    if (*(int *)D_006EA340 == 0) {
        HUDMessage_type();
        __si_type_info_construct(D_006EA340, D_003CFF38, D_003FC118);
    }
    return D_006EA340;
}
