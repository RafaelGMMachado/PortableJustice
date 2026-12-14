/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FB1B8, 4");
asm(".extern D_003FB1BC, 4");
asm(".extern D_003FB1C0, 4");
asm(".extern D_003FB1C4, 4");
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
typedef struct EB8 { u8 b[0xB8]; } EB8;
extern int D_003FB1B8;
extern f32 D_003FB1BC, D_003FB1C0;
extern u32 D_003FB1C4;
extern I3 D_006C2D50;
extern EB8 D_006C2D60[2], D_006C2ED0;
extern struct O D_006C3010;
extern void FUN_0038aaa8(EB8 *);
extern void FUN_001f7a00(EB8 *);
extern void FUN_0038d260(EB8 *, int);

void FUN_001cda50(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB1B8);
            D_003FB1BC = 48.0f;
            D_003FB1C0 = 84.0f;
            D_003FB1C4 = 0xFF00CCFF;
            i3_ctor(&D_006C2D50);
            CTORS(EB8, D_006C2D60, 2, FUN_0038aaa8)
            FUN_001f7a00(&D_006C2ED0);
            FUN_0018b780(&D_006C3010, 200, 200, 150, 300, 200, 175, 100, 2.0f, 5.0f, -20.0f, 0, 1, 2, 2, 0);
        } else {
            FUN_0038d260(&D_006C2ED0, 2);
            FUN_0017c738(&D_003FB1B8, 2);
        }
    }
}
