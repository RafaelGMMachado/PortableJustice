#include "../include/function_names.h"
struct O { char p[0x50]; short h; };

void FMorph_v8(struct O *o, int v)
{
    o->h = v;
}
