#include "../include/function_names.h"
struct O { char p0[0x39C]; void *x39C; char p3A0[0x30]; void *vt; };
extern char D_003B1AD0[];
extern void heap_free(void *);
extern void FUN_0017c7e8(void *);
void ClothBase_destroy(struct O *o, int flags)
{
    o->vt = D_003B1AD0;
    heap_free(o->x39C);
    if (flags & 1) {
        FUN_0017c7e8(o);
    }
}
