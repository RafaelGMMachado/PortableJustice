/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FB3F8, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* construção e destruição de vetor, como o g++ 2.95 gera */
#define CTORS(T, arr, n, f) { T *p = arr; int i; for (i = (n) - 1; i != -1; i--) { f(p); p++; } }
#define DTORS(T, arr, n, call) if (arr) { T *p = (T *)(arr) + (n); while (p != (T *)(arr)) { p--; call; } }

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
struct O { int pad; int a; int b; char rest[0x4C]; };
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
extern struct O D_006C5AE8, D_006C5B40, D_006C5B98, D_006C5BF0;
extern int D_003FB3F8;
extern V3 D_006C5AB8[4];

void FUN_00223588(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB3F8);
            {
                V3 *p = D_006C5AB8;

                v3_set(p, 0.7071f, 0.7071f, 0.0f);
                p++;
                v3_set(p, -0.7071f, 0.7071f, 0.0f);
                p++;
                v3_set(p, -0.7071f, -0.7071f, 0.0f);
                p++;
                v3_set(p, 0.7071f, -0.7071f, 0.0f);
            }
            FUN_0018b780(&D_006C5AE8, 128, 128, 128, 30, 128, 128, 128, 10.0f, 5.0f, -5.0f, 0, 2, 1, 8, 0);
            FUN_0018b780(&D_006C5B40, 0, 0, 128, 30, 0, 0, 128, 10.0f, 5.0f, -5.0f, 0, 2, 1, 8, 0);
            FUN_0018b780(&D_006C5B98, 100, 100, 128, 30, 100, 100, 128, 10.0f, 5.0f, 0.0f, 0, 1, 2, 9, 0);
            FUN_0018b780(&D_006C5BF0, 128, 128, 128, 30, 128, 128, 128, 100.0f, 50.0f, 0.0f, 0, 2, 1, 9, 0);
        } else {
            FUN_0017c738(&D_003FB3F8, 2);
        }
    }
}
