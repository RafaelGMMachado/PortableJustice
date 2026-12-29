#include "../include/function_names.h"
asm(".extern D_003FC130, 8");
extern char D_006EA390[];
extern char D_003D01B0[];
extern char D_003FC130[8];
extern void ThreadSystem_LevelScriptFunction_22_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *LevelScriptThreads_type(void)
{
    if (*(int *)D_006EA390 == 0) {
        ThreadSystem_LevelScriptFunction_22_type();
        __si_type_info_construct(D_006EA390, D_003D01B0, D_003FC130);
    }
    return D_006EA390;
}
