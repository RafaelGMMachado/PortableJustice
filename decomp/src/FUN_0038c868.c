#include "../include/function_names.h"
extern int D_003F81D0;
asm(".extern D_003F81D0, 4");
extern void string_manager_create(void);

int FUN_0038c868(void)
{
    if (!D_003F81D0)
        string_manager_create();
    return D_003F81D0;
}
