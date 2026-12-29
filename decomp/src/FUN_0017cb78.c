#include "../include/function_names.h"
extern void heap_free(int);

void MemPool_v3(int a, int b)
{
    heap_free(b);
}
