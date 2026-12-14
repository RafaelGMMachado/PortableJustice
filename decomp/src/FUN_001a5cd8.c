/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FB078, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* construção e destruição de vetor, como o g++ 2.95 gera */
#define CTORS(T, arr, n, f) { T *p = arr; int i; for (i = (n) - 1; i != -1; i--) { f(p); p++; } }
#define DTORS(T, arr, n, call) if (arr) { T *p = (T *)(arr) + (n); while (p != (T *)(arr)) { p--; call; } }

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
typedef struct E50 { u8 b[0x50]; } E50;
typedef struct E24 { u8 b[0x24]; } E24;
extern int D_003FB078;
extern E50 D_00696A10[0x20];
extern E24 D_00697420[0x20];
extern char D_00697410[0x10], D_003D37D8[], D_003D3470[];
extern void FUN_0038af78(E50 *);
extern void FUN_0038afc8(E50 *, int);
extern void FUN_0038b020(E24 *);
extern void FUN_00177078(char *, char *, char *);

void FUN_001a5cd8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB078);
            CTORS(E50, D_00696A10, 0x20, FUN_0038af78)
            FUN_00177078(D_00697410, D_003D37D8, D_003D3470);
            CTORS(E24, D_00697420, 0x20, FUN_0038b020)
        } else {
            DTORS(E50, D_00696A10, 0x20, FUN_0038afc8(p, 0))
            FUN_0017c738(&D_003FB078, 2);
        }
    }
}
