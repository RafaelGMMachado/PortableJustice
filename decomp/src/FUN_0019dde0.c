#include "../include/function_names.h"
extern int FUN_00323480(int, int *);
extern void debug_print(int, char *);
extern char D_003D2C98[];
struct O { int x; int h; };

int ScriptFileHelper_v2(struct O *o)
{
    int v;

    if (o->h == 0) {
        debug_print(0x1000, D_003D2C98);
        return 0;
    }
    if (FUN_00323480(o->h, &v) != 0)
        return 0;
    return v;
}
