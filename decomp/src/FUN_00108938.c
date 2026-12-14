/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FA900, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* construção e destruição de vetor, como o g++ 2.95 gera */
#define CTORS(T, arr, n, f) { T *p = arr; int i; for (i = (n) - 1; i != -1; i--) { f(p); p++; } }
#define DTORS(T, arr, n, call) if (arr) { T *p = (T *)(arr) + (n); while (p != (T *)(arr)) { p--; call; } }

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
typedef struct Sub { s32 a, b; u8 pad[0x14]; s16 h; } Sub;
typedef struct It { s32 a; u8 b, c; Sub s[1]; } It;
extern void FUN_00108510(It *, int);

static inline void sub_ctor(Sub *s) { s->a = 0; s->b = 0; s->h = 0; }
static inline void it_ctor(It *t)
{
    t->a = 0;
    CTORS(Sub, t->s, 1, sub_ctor)
    t->c = 1;
}
typedef struct E3C { u8 b[0x3C]; } E3C;
typedef struct Big { s32 a, p4, p8, c, d, e, p18; E3C v[0x40]; } Big;
extern int D_003FA900;
extern Big D_003FCB00[0xA5];
extern It D_00498810;
extern void FUN_00104d68(E3C *);

static inline void big_ctor(Big *b)
{
    b->a = 0;
    b->c = 0;
    b->d = 0;
    b->e = 0;
    CTORS(E3C, b->v, 0x40, FUN_00104d68)
}

void FUN_00108938(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FA900);
            CTORS(Big, D_003FCB00, 0xA5, big_ctor)
            it_ctor(&D_00498810);
        } else {
            FUN_00108510(&D_00498810, 2);
            FUN_0017c738(&D_003FA900, 2);
        }
    }
}
