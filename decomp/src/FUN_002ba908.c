#include "../include/function_names.h"
struct VEnt { short delta; short index; char *(*fn)(char *); };
struct W { struct VEnt *vt; };
extern struct W *handle_target(char *);

char *StandardTarget_v9(char *o)
{
    char *r;
    if (*(int *)(o + 0x14) == 0) {
        struct W *w = handle_target(o + 4);
        r = w->vt[1].fn((char *)w + w->vt[1].delta);
    } else {
        r = o + 8;
    }
    return r;
}
