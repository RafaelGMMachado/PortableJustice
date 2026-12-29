#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI)));
struct V { int x, y, z; };
struct O {
    char p[0x48C];
    int f48C;
    int f490;
    int f494;
    char q[0x4C8 - 0x498];
    int f4C8;
    char r[0x4EC - 0x4CC];
    struct V v4EC;
};
extern char D_003E8CF8[];
void FUN_002cae10(struct O *, char *);
s64 actor_get_flags(struct O *);
void FUN_00188fd0(struct O *, s64);

static inline void vzero(struct V *v)
{
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

void FUN_002f46c0(struct O *o)
{
    struct V t;

    vzero(&t);
    o->f48C = 1;
    o->f4C8 = 1;
    o->f494 = 0;
    o->v4EC = t;
    FUN_002cae10(o, D_003E8CF8);
    FUN_00188fd0(o, actor_get_flags(o) & ~0x200);
}
