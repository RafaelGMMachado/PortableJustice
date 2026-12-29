#include "../include/function_names.h"
asm(".extern D_003FC0E0, 8");
extern char D_006EA328[];
extern char D_003CDA60[];
extern char D_003FC0E0[8];
extern void GadsManager_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *GadsManagerImpl_type(void)
{
    if (*(int *)D_006EA328 == 0) {
        GadsManager_type();
        __si_type_info_construct(D_006EA328, D_003CDA60, D_003FC0E0);
    }
    return D_006EA328;
}
