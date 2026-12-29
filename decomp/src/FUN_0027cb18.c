#include "../include/function_names.h"
struct V { char p[0xD0]; short d; char q[2]; void (*fn)(void *, int, int); };
extern void StandardEffects_v9(void *, int);

void ActorProjectile_v30(char *o, int arg)
{
    struct V *v;
    StandardEffects_v9(o + 0xA8, arg);
    v = *(struct V **)o;
    v->fn(o + v->d, 1, 0);
}
