#include "../include/function_names.h"
struct R { int type; union { float f; int *p; } u; };
struct V { short delta; short index; struct R *(*fn)(void *, int, int, int, int); };
struct O { struct V *vt; };

int GadsManagerImpl_v7(struct O *o, int a, int b, int c, int *out)
{
    struct R *r = o->vt[5].fn((char *)o + o->vt[5].delta, a, b, c, 1);
    if (r && r->type == 1) {
        *out = (int)r->u.f;
        return 1;
    }
    return 0;
}
