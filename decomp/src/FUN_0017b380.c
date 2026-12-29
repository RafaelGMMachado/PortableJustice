#include "../include/function_names.h"
asm(".extern D_003F7C90, 4");
extern int D_003F7C90;
extern char D_003F7C98[];
extern void *heap_alloc(int, void *, int);

void *FUN_0017b380(int a)
{
    D_003F7C90++;
    return heap_alloc(a, D_003F7C98, 0);
}
