#include "../include/function_names.h"
struct VEnt { short delta; short index; int (*fn)(void *, int); };
struct G { struct VEnt *vt; };
struct Out { int a; int b; };
extern struct G *D_003F81D0;
extern void string_manager_create(void);
extern void FUN_001a7560(struct Out *o, int v);

struct Out *string_key_make(struct Out *o, int key)
{
    int r;
    if (D_003F81D0 == 0)
        string_manager_create();
    r = D_003F81D0->vt[1].fn((char *)D_003F81D0 + D_003F81D0->vt[1].delta, key);
    if (r != 0) {
        FUN_001a7560(o, r);
    } else {
        o->a = key;
        o->b = 0;
    }
    return o;
}
