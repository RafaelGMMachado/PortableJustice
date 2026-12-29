#include "../include/function_names.h"
asm(".extern D_003F7C90, 4");
extern int D_003F7C90;
extern void heap_release(unsigned char *);

void FUN_0017b3b0(unsigned char *ptr)
{
    D_003F7C90--;
    heap_release(ptr);
}
