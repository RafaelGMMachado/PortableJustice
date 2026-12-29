/* Allocates 0x74 bytes, constructs and stores the object. */
#include "../include/function_names.h"
extern void *FUN_0017b478(int, char *);
extern int GadsManagerImpl_construct(void *);
extern char D_003CD378[];
extern int D_003F7540;
asm(".extern D_003F7540, 4");

void gads_manager_create(void)
{
    D_003F7540 = GadsManagerImpl_construct(FUN_0017b478(0x74, D_003CD378));
}
