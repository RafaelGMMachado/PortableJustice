#include "../include/function_names.h"
#include "../include/common.h"
struct Vec { int a, b, c; };
struct O { char *vt; char pad[0x54]; int x58; };
extern char D_003B7938[];
extern void GameObject_construct_00188550(struct O *, int, struct Vec *, int);
extern s64 actor_get_flags(struct O *);
#ifdef __mips__
extern void FUN_00188fd0(struct O *, s64);
#else
extern void FUN_00188fd0(struct O *, s64);
#endif

struct O *TriggerParams_construct(struct O *o, struct Vec *v, int c)
{
    struct Vec t = *v;

    GameObject_construct_00188550(o, 0, &t, c);
    o->x58 = 0;
    o->vt = D_003B7938;
    FUN_00188fd0(o, actor_get_flags(o) | 0x8200200);
    return o;
}
