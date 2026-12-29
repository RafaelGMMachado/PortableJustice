#include "../include/function_names.h"
#include "../include/common.h"
struct VEnt { short delta; short index; void *(*fn)(void *); };
#define VC(o, n) ((struct VEnt *)*(void **)(o))[n].fn((char *)(o) + ((struct VEnt *)*(void **)(o))[n].delta)
extern void *handle_target(void *);
extern u64 actor_get_flags(void *);

u64 FUN_002cb948(void *self)
{
    void *a = VC(self, 36);
    void *b = VC(a, 9);
    void *c = VC(b, 6);
    void *d = VC(c, 6);
    return (actor_get_flags(handle_target(d)) >> 35) & 1;
}
