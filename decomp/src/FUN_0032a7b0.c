/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FC010, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
typedef struct E44 { u8 b[0x44]; } E44;
extern int D_003FC010;
extern E44 D_006D18D0[0x80];
extern void FUN_0039fda8(E44 *);

void FUN_0032a7b0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FC010);
            {
                E44 *p = D_006D18D0;
                int i;

                for (i = 0x7F; i != -1; i--) {
                    FUN_0039fda8(p);
                    p++;
                }
            }
        } else {
            FUN_0017c738(&D_003FC010, 2);
        }
    }
}
