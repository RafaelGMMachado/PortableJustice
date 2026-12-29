#include "../include/function_names.h"
struct O { int x0; void *x4; };
extern int amx_GetAddr(void *, int, int **);

int ScriptFileHelper_v7(struct O *o, int addr, int **phys)
{
    return amx_GetAddr(o->x4, addr, phys) == 0;
}
