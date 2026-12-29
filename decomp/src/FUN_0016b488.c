/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
#include "../include/function_names.h"
asm(".extern D_003FAD30, 4");
asm(".extern D_003FAD34, 4");
asm(".extern D_003FAD38, 4");
asm(".extern D_003FAD40, 4");
asm(".extern D_003FAD48, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
typedef struct H6 { s16 a, b, c; } H6;
typedef struct I3 { s32 a, b, c; } I3;
extern int D_003FAD30;
extern f32 D_003FAD34, D_003FAD38;
extern int *D_003FAD40, *D_003FAD48;
extern H6 D_00575AB8[2];
extern I3 D_00575AC8;
extern void FUN_00167e40(H6 *);
extern void handle_set(int **, int);
extern void list_free_all(int **);

static inline void i3_ctor(I3 *p) { p->a = 0; p->b = 0; p->c = 0; }

void FUN_0016b488(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAD30);
            D_003FAD34 = 48.0f;
            D_003FAD38 = 84.0f;
            {
                H6 *p = D_00575AB8;
                int i;

                for (i = 1; i != -1; i--) {
                    FUN_00167e40(p);
                    p++;
                }
            }
            i3_ctor(&D_00575AC8);
            D_003FAD40 = 0;
            handle_set(&D_003FAD40, 0);
            D_003FAD48 = 0;
            handle_set(&D_003FAD48, 0);
        } else {
            list_free_all(&D_003FAD48);
            list_free_all(&D_003FAD40);
            FUN_0017c738(&D_003FAD30, 2);
        }
    }
}
