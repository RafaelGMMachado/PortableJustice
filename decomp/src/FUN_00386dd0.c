#include "../include/function_names.h"
extern void MemPool_destroy(void *, int);

void ScratchPadMemPool_v1(void *o, int flags)
{
    MemPool_destroy(o, flags);
}
