#include "../include/function_names.h"
extern int FUN_003237b0(int, int, int *);
extern int amx_GetAddr(int, int, int **);
struct O { int x; int h; };

int ScriptFileHelper_v6(struct O *o, int a1, int *out)
{
    int v;
    int *p;

    if (o->h != 0) {
        if (FUN_003237b0(o->h, a1, &v) != 0)
            return 0;
        p = 0;
        if (amx_GetAddr(o->h, v, &p) != 0)
            return 0;
        *out = *p;
        return 1;
    }
    return 0;
}
