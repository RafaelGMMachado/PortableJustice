#include "../include/function_names.h"
asm(".extern D_003FC1C0, 8");
extern char D_006EB180[];
extern char D_003D49A0[];
extern char D_003FC1C0[8];
extern void StringManager_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *StringManagerImpl_type(void)
{
    if (*(int *)D_006EB180 == 0) {
        StringManager_type();
        __si_type_info_construct(D_006EB180, D_003D49A0, D_003FC1C0);
    }
    return D_006EB180;
}
