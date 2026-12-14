/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FACA0, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
typedef struct I3 { s32 a, b, c; } I3;
extern int D_003FACA0;
extern I3 D_005759E0[2], D_005759F8, D_00575A08;

static inline void i3_ctor(I3 *p) { p->a = 0; p->b = 0; p->c = 0; }

void FUN_00167d70(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FACA0);
            {
                I3 *p = D_005759E0;
                int i;

                for (i = 1; i != -1; i--) {
                    i3_ctor(p);
                    p++;
                }
            }
            i3_ctor(&D_005759F8);
            i3_ctor(&D_00575A08);
        } else {
            FUN_0017c738(&D_003FACA0, 2);
        }
    }
}
