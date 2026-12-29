#include "../include/function_names.h"
struct S { int a, pad, b, c; };
extern struct S *FUN_0015c9f8(int, int *);
extern char D_003CCC18[];
extern void debug_print(int, char *, ...);

int GadsManagerImpl_v20(int key, int *name)
{
    struct S *s = FUN_0015c9f8(key, name);
    int r;
    if (s) {
        r = s->b;
    } else {
        debug_print(0x800, D_003CCC18, *name);
        r = -1;
    }
    return r;
}
