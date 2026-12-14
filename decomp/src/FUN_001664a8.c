/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FAB90, 4");
asm(".extern D_003FAB94, 4");
asm(".extern D_003FAB98, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* construção e destruição de vetor, como o g++ 2.95 gera */
#define CTORS(T, arr, n, f) { T *p = arr; int i; for (i = (n) - 1; i != -1; i--) { f(p); p++; } }
#define DTORS(T, arr, n, call) if (arr) { T *p = (T *)(arr) + (n); while (p != (T *)(arr)) { p--; call; } }

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
typedef struct I3 { s32 a, b, c; } I3;
static inline void i3_ctor(I3 *p) { p->a = 0; p->b = 0; p->c = 0; }
struct O { int pad; int a; int b; char rest[0x4C]; };
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);
extern int D_003FAB90;
extern f32 D_003FAB94, D_003FAB98;
extern char D_00575140[0x18];
extern I3 D_00575158[2], D_00575170, D_00575180[4], D_005751B0[4];
extern struct O D_005751E0;
extern void FUN_00166480(char *);

void FUN_001664a8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAB90);
            D_003FAB94 = 48.0f;
            D_003FAB98 = 84.0f;
            FUN_00166480(D_00575140);
            CTORS(I3, D_00575158, 2, i3_ctor)
            i3_ctor(&D_00575170);
            CTORS(I3, D_00575180, 4, i3_ctor)
            CTORS(I3, D_005751B0, 4, i3_ctor)
            FUN_0018b780(&D_005751E0, 200, 200, 150, 300, 200, 175, 100, 2.0f, 5.0f, -20.0f, 0, 1, 2, 2, 0);
        } else {
            FUN_0017c738(&D_003FAB90, 2);
        }
    }
}
