/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FB0C0, 4");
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
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
typedef struct E14 { u8 b[0x14]; } E14;
extern int D_003FB0C0;
extern It D_0069DDC0[2];
extern V3 D_0069DE10[2];
extern E14 D_0069DE28[2];
extern void FUN_0038b038(E14 *);

void FUN_001a6fc0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB0C0);
            CTORS(It, D_0069DDC0, 2, it_ctor)
            {
                V3 *p = D_0069DE10;

                v3_set(p, -0.5f, -0.5f, 0.5f);
                p++;
                v3_set(p, 0.5f, -0.5f, 0.5f);
            }
            CTORS(E14, D_0069DE28, 2, FUN_0038b038)
        } else {
            DTORS(It, D_0069DDC0, 2, FUN_00108510(p, 0))
            FUN_0017c738(&D_003FB0C0, 2);
        }
    }
}
