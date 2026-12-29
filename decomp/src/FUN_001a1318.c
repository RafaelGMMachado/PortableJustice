#include "../include/function_names.h"
typedef struct S { char p[0x3C]; int a3C; int a40; int a44; short a48; short pad; int a4C; } S;
extern char D_003D3068[];
extern char D_003D3090[];
extern S *FUN_001a0f88(int);
extern int FUN_001a34c8(void);
extern void debug_print(int, char *, ...);
extern void FUN_001a1668(int, int, int, int, int, int, int, int);

void FUN_001a1318(int a, int b, int c)
{
    S *s = FUN_001a0f88(b);
    if (s != 0) {
        debug_print(8, D_003D3068, s);
        if (s->a3C == 0) {
            debug_print(8, D_003D3090);
            return;
        }
        FUN_001a1668(a, FUN_001a34c8(), c, s->a40, s->a3C, s->a44, s->a48, s->a4C);
    }
}
