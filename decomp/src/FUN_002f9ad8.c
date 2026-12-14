/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FBD18, 4");
asm(".extern D_003FBD1C, 4");
asm(".extern D_003FBD20, 4");
asm(".extern D_003FBD24, 4");
asm(".extern D_003FBD28, 4");
asm(".extern D_003FBD2C, 4");
asm(".extern D_003FBD30, 4");
asm(".extern D_003FBD34, 4");
asm(".extern D_003FBD38, 4");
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
extern struct O D_006CCAC0, D_006CCB18;
extern int D_003FBD18;
extern V3 D_006CCA70, D_006CCA80, D_006CCA90, D_006CCAA0, D_006CCAB0;
extern f32 D_003FBD1C, D_003FBD20, D_003FBD24, D_003FBD28, D_003FBD2C, D_003FBD30, D_003FBD34, D_003FBD38;
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

void FUN_002f9ad8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBD18);
            {
                V3 t;
                f32 k = 120.0f, k2 = 96.0f;
                
                D_003FBD1C = 48.0f;
                D_003FBD20 = 84.0f;
                v3_set(&D_006CCA70, -2.0f, 0.0f, 124.5f);
                v3_set(&t, -5.0f, k, 0.0f);
                v3_add(&D_006CCA80, &t, &D_006CCA70);
                v3_set(&t, -5.0f, -k, 0.0f);
                v3_add(&D_006CCA90, &t, &D_006CCA70);
                v3_set(&t, -k2, 0.0f, 0.0f);
                v3_add(&D_006CCAA0, &t, &D_006CCA70);
                v3_set(&t, -6000.0f, 0.0f, 0.0f);
                v3_add(&D_006CCAB0, &t, &D_006CCA70);
                D_003FBD24 = 180.0f;
                D_003FBD28 = 360.0f;
                D_003FBD2C = 96.0f;
                D_003FBD30 = 24.0f;
                D_003FBD34 = 300.0f;
                D_003FBD38 = 144.0f;
            }
            FUN_0018b780(&D_006CCAC0, 200, 200, 0, 6, 200, 200, 0, 100.0f, 0.0f, 0.0f, 4, 3, 1, 5, 0);
            FUN_0018b780(&D_006CCB18, 255, 107, 0, 60, 255, 255, 0, 30.0f, 10.0f, -10.0f, -36, 1, 1, 8, 0);
        } else {
            FUN_0017c738(&D_003FBD18, 2);
        }
    }
}
