#include "../include/function_names.h"
struct Obj { char pad[0x48]; int f48; int f4C; int f50; };
extern void heap_free(int);

void ScratchPadMemPool_v3(struct Obj *o)
{
    o->f50 = 0;
    heap_free(o->f4C);
    o->f48 = 0;
}
