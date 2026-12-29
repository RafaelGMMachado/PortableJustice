#include "../include/function_names.h"
struct V3 { float x, y, z; };
struct O {
    char *vt;
    short s4, s6, s8, sA;
    struct V3 v;
    char b18, b19, b1A, b1B, b1C;
};
extern char D_003C34E8[];
extern void IActivityMetrics_construct(struct O *);

struct O *StandardActivityMetrics_construct(struct O *o, struct V3 *v)
{
    IActivityMetrics_construct(o);
    o->vt = D_003C34E8;
    o->s4 = 0x48;
    o->s8 = 0x4000;
    o->s6 = 0x1E0;
    o->sA = 0x1E0;
    o->v = *v;
    o->b19 = 0x14;
    o->b1A = 0x64;
    o->b18 = 0;
    o->b1B = 0;
    o->b1C = 0;
    return o;
}
