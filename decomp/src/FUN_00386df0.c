#include "../include/function_names.h"
asm(".extern D_003FC138, 8");
extern char D_006EA3A0[];
extern char D_003D19A0[];
extern char D_003FC138[8];
extern void MemPool_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *ScratchPadMemPool_type(void)
{
    if (*(int *)D_006EA3A0 == 0) {
        MemPool_type();
        __si_type_info_construct(D_006EA3A0, D_003D19A0, D_003FC138);
    }
    return D_006EA3A0;
}
