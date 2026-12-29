/* Creates an object (size 0x111C), wraps it and stores the result in a global. */
#include "../include/function_names.h"
extern char D_003D4808[];
extern int D_003F81D0;
extern int FUN_0017b478(int, char *);
extern int StringManagerImpl_construct(int);

void string_manager_create(void)
{
    int r = FUN_0017b478(0x111C, D_003D4808);
    if (r)
        r = StringManagerImpl_construct(r);
    D_003F81D0 = r;
}
