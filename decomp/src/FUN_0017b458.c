#include "../include/function_names.h"
extern void heap_release(void *);

void heap_free(void *ptr)
{
    heap_release(ptr);
}
