/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
#include "../include/function_names.h"
asm(".extern D_003FB558, 4");
asm(".extern D_003FB55C, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* construção e destruição de vetor, como o g++ 2.95 gera */
#define CTORS(T, arr, n, f) { T *p = arr; int i; for (i = (n) - 1; i != -1; i--) { f(p); p++; } }
#define DTORS(T, arr, n, call) if (arr) { T *p = (T *)(arr) + (n); while (p != (T *)(arr)) { p--; call; } }

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
struct O { int pad; int a; int b; char rest[0x4C]; };
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);
extern struct O D_006C6DD0, D_006C6E28, D_006C6E80, D_006C6ED8, D_006C6F30;
extern int D_003FB558;
extern f32 D_003FB55C;
extern f32 lib_powf(f32, f32);

void FUN_0024e568(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB558);
            D_003FB55C = lib_powf(0.93f, 1.0f);
            FUN_0018b780(&D_006C6DD0, 250, 100, 100, 164, 250, 0, 0, 14.0f, 0.0f, 5.76f, 132, 1, 1, 4, 0);
            FUN_0018b780(&D_006C6E28, 250, 100, 100, 255, 250, 0, 0, 14.0f, 0.0f, 5.76f, 132, 1, 3, 4, 0);
            FUN_0018b780(&D_006C6E80, 250, 120, 120, 200, 250, 0, 0, 150.0f, 15.0f, 0.0f, 0, 1, 1, 9, 0);
            FUN_0018b780(&D_006C6ED8, 230, 0, 0, 128, 60, 0, 0, 25.0f, 0.05f, -2.0f, 0, 1, 1, 9, 0);
            FUN_0018b780(&D_006C6F30, 250, 120, 120, 64, 64, 0, 0, 40.0f, 40.0f, 0.0f, 0, 0, 1, 6, 0);
        } else {
            FUN_0017c738(&D_003FB558, 2);
        }
    }
}
