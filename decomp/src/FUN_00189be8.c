/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
#include "../include/function_names.h"
asm(".extern D_003FAF38, 4");
asm(".extern D_003FAF40, 4");
asm(".extern D_003FAF48, 4");
asm(".extern D_003FAF50, 4");
asm(".extern D_003FAF58, 4");
asm(".extern D_003FAF60, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* construção e destruição de vetor, como o g++ 2.95 gera */
#define CTORS(T, arr, n, f) { T *p = arr; int i; for (i = (n) - 1; i != -1; i--) { f(p); p++; } }
#define DTORS(T, arr, n, call) if (arr) { T *p = (T *)(arr) + (n); while (p != (T *)(arr)) { p--; call; } }

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
typedef struct I3 { s32 a, b, c; } I3;
static inline void i3_ctor(I3 *p) { p->a = 0; p->b = 0; p->c = 0; }
typedef struct Hnd { int w; } Hnd;
static inline void h_ctor(Hnd *p) { p->w = 0; }
extern void list_free_all(Hnd *);
extern int D_003FAF38;
extern I3 D_005CE810[4];
extern Hnd D_003FAF40, D_003FAF48, D_003FAF50, D_003FAF58, D_003FAF60;
extern Hnd D_005CE840[15], D_005CE880[60], D_005CE970[120][120], D_005DCA70[120][120];
#ifdef __mips__
/* os dois vetores são vizinhos: no jogo o fim de um é o endereço do símbolo seguinte */
extern Hnd D_005EAB70[];
#define END_5CE970 ((Hnd *)D_005DCA70)
#define END_5DCA70 D_005EAB70
#else
#define END_5CE970 ((Hnd *)D_005CE970 + 14400)
#define END_5DCA70 ((Hnd *)D_005DCA70 + 14400)
#endif
typedef Hnd Row[120];
static inline void row_ctor(Row *r) { CTORS(Hnd, *r, 120, h_ctor) }

void FUN_00189be8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAF38);
            CTORS(I3, D_005CE810, 4, i3_ctor)
            h_ctor(&D_003FAF40);
            CTORS(Hnd, D_005CE840, 15, h_ctor)
            CTORS(Hnd, D_005CE880, 60, h_ctor)
            h_ctor(&D_003FAF48);
            h_ctor(&D_003FAF50);
            h_ctor(&D_003FAF58);
            CTORS(Row, D_005CE970, 120, row_ctor)
            CTORS(Row, D_005DCA70, 120, row_ctor)
            h_ctor(&D_003FAF60);
        } else {
            list_free_all(&D_003FAF60);
            if (D_005DCA70) {
                Hnd *p = END_5DCA70;

                while (p != (Hnd *)D_005DCA70) {
                    p--;
                    list_free_all(p);
                }
            }
            if (D_005CE970) {
                Hnd *p = END_5CE970;

                while (p != (Hnd *)D_005CE970) {
                    p--;
                    list_free_all(p);
                }
            }
            list_free_all(&D_003FAF58);
            list_free_all(&D_003FAF50);
            list_free_all(&D_003FAF48);
            DTORS(Hnd, D_005CE880, 60, list_free_all(p))
            DTORS(Hnd, D_005CE840, 15, list_free_all(p))
            list_free_all(&D_003FAF40);
            FUN_0017c738(&D_003FAF38, 2);
        }
    }
}
