#include "../include/function_names.h"
struct R { char pad[0x2C]; void *p2c; };
struct Obj { char pad[0x30]; void *h; };

extern struct R *FUN_003289e8(void *, int);
extern void FUN_00334b58(void *, struct R *);

int FSprite_v23(struct Obj *o, int key)
{
    struct R *r = FUN_003289e8(o->h, key);

    if (r && r->p2c)
        FUN_00334b58(o->h, r);
    return 0;
}
