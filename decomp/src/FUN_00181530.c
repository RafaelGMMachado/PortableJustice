/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FAF08, 4");
asm(".extern D_003FAF10, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
typedef struct I3 { s32 a, b, c; } I3;
extern int D_003FAF08;
extern s8 D_003FAF10;
extern s16 D_003FAF12;
extern V3 D_005CE718, D_005CE728;
extern I3 D_005CE738;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void i3_ctor(I3 *p) { p->a = 0; p->b = 0; p->c = 0; }

void FUN_00181530(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAF08);
            v3_set(&D_005CE718, 128.0f, 128.0f, 128.0f);
            i3_ctor(&D_005CE738);
            D_003FAF12 = 0;
            D_005CE728 = D_005CE718;
            D_003FAF10 = -1;
        } else {
            FUN_0017c738(&D_003FAF08, 2);
        }
    }
}
