#include "../include/function_names.h"
struct VEnt { short delta; short index; void *(*fn)(void *); };
struct Obj { int w0; int w4; int state; int val; struct VEnt *vt; };
extern char D_003E52F0[];
extern char *FUN_002a1468(void *x, int *px);
extern void debug_print(int a, char *b);
extern void FUN_00174bc8(char *a, void *b, void *c);

void FUN_002a13d8(struct Obj *arg0)
{
    void *x = arg0->vt[3].fn((char *)arg0 + arg0->vt[3].delta);
    if (x == 0) {
        debug_print(2, D_003E52F0);
        return;
    }
    {
        int y = -1;
        char *r = FUN_002a1468(x, &y);
        arg0->state = 1;
        arg0->val = y;
        FUN_00174bc8(r + 0x6C, &arg0->w4, arg0);
    }
}
