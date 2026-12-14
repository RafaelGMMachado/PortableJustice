/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FBDE0, 4");
asm(".extern D_003FBDE4, 4");
asm(".extern D_003FBDE8, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern int D_003FBDE0;
extern f32 D_003FBDE4, D_003FBDE8;
extern V3 D_006CDE50[3];

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

void FUN_00308550(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBDE0);
            D_003FBDE4 = 48.0f;
            D_003FBDE8 = 84.0f;
            {
                V3 *p = D_006CDE50;

                v3_set(p, -1920.0f, 0.0f, 0.0f);
                p++;
                v3_set(p, 0.0f, 600.0f, 0.0f);
                p++;
                v3_set(p, 0.0f, 490.0f, 0.0f);
            }
        } else {
            FUN_0017c738(&D_003FBDE0, 2);
        }
    }
}
