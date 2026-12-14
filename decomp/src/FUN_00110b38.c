/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FA930, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
typedef struct Sub { s32 a, b; u8 pad[0x14]; s16 h; } Sub;
typedef struct It { s32 a; u8 b, c; Sub s[1]; } It;
extern int D_003FA930;
extern It D_004BFD80[2][4];
extern void FUN_00108510(It *, int);

static inline void sub_ctor(Sub *s) { s->a = 0; s->b = 0; s->h = 0; }
static inline void it_ctor(It *t)
{
    Sub *p;
    int i;

    t->a = 0;
    p = t->s;
    for (i = 0; i != -1; i--) {
        sub_ctor(p);
        p++;
    }
    t->c = 1;
}

void FUN_00110b38(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FA930);
            {
                It (*q)[4] = D_004BFD80;
                int i;

                for (i = 1; i != -1; i--) {
                    It *p = *q;
                    int j;

                    for (j = 3; j != -1; j--) {
                        it_ctor(p);
                        p++;
                    }
                    q++;
                }
            }
        } else {
            if (D_004BFD80) {
                It *p = (It *)D_004BFD80 + 8;

                while (p != (It *)D_004BFD80) {
                    p--;
                    FUN_00108510(p, 0);
                }
            }
            FUN_0017c738(&D_003FA930, 2);
        }
    }
}
