#include "../include/common.h"
struct VEnt { short delta; short index; void *(*fn)(void *); };
#define VC(o, n) ((struct VEnt *)*(void **)(o))[n].fn((char *)(o) + ((struct VEnt *)*(void **)(o))[n].delta)
extern void *FUN_0025a298(void *);
extern u64 FUN_00188fc8(void *);

u64 FUN_002cb948(void *self)
{
    void *a = VC(self, 36);
    void *b = VC(a, 9);
    void *c = VC(b, 6);
    void *d = VC(c, 6);
    return (FUN_00188fc8(FUN_0025a298(d)) >> 35) & 1;
}
