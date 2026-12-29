#include "../include/function_names.h"
struct O { char pad[0x44]; void *vt; int f48, f4c, f50, f54; };
extern char D_003B6700[];
extern void MemPool_construct(struct O *, int, unsigned int, int, int);

struct O *ScratchPadMemPool_construct(struct O *o, int a1, unsigned int a2, int a3, int t0)
{
    MemPool_construct(o, a1, a2, a3, t0);
    o->f48 = 0;
    o->vt = D_003B6700;
    o->f4c = 0;
    o->f50 = 0;
    o->f54 = 0;
    return o;
}
