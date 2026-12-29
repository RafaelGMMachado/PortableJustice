#include "../include/function_names.h"
asm(".extern D_003FC238, 4");
extern int D_003FC238;
extern char D_003E5BF8[];
extern void __user_type_info_construct(int *, char *);

int *SpawnEffectInterface_type(void)
{
    int *p = &D_003FC238;
    if (*p == 0) __user_type_info_construct(p, D_003E5BF8);
    return p;
}
