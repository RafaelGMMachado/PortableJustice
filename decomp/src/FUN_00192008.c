/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FAFA0, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* construção e destruição de vetor, como o g++ 2.95 gera */
#define CTORS(T, arr, n, f) { T *p = arr; int i; for (i = (n) - 1; i != -1; i--) { f(p); p++; } }
#define DTORS(T, arr, n, call) if (arr) { T *p = (T *)(arr) + (n); while (p != (T *)(arr)) { p--; call; } }

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
struct O { int pad; int a; int b; char rest[0x4C]; };
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);
typedef struct E20 { u8 b[0x20]; } E20;
typedef struct E24 { u8 b[0x24]; } E24;
typedef struct E1038 { u8 b[0x1038]; } E1038;
typedef struct E734 { u8 b[0x734]; } E734;
extern int D_003FAFA0;
extern struct O D_005ECB00, D_005ECB58, D_005ECBB0, D_005ECC08, D_005F4500;
extern char D_005ECC60[0x1000], D_005EDC60[0x10], D_005EDC70[0x10], D_005EDC80[0x80], D_003D1F30[], D_003D1F40[], D_003D1F50[], D_003D1F60[];
extern E20 D_005EDD00[0x100];
extern E24 D_005EFD00[0x200];
extern E1038 D_005F4558[0x10];
extern E734 D_006048D8[0x28];
extern void FUN_00388970(char *);
extern void FUN_00177078(char *, char *, char *);
extern void FUN_003888d0(E20 *);
extern void FUN_003888e8(E24 *);
extern void FUN_00388910(E1038 *);
extern void FUN_00191f90(E734 *);

void FUN_00192008(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAFA0);
            FUN_0018b780(&D_005ECB00, 128, 128, 128, 101, 128, 128, 128, 93.931114f, 120.16003f, 0.000357f, 5, 3, 0, 2, 0);
            FUN_0018b780(&D_005ECB58, 128, 128, 128, 70, 128, 128, 128, 101.27708f, 101.972664f, -5.212015f, 0, 3, 0, 2, 0);
            FUN_0018b780(&D_005ECBB0, 29, 44, 135, 162, 34, 30, 135, 9.730556f, 43.223427f, 11.480331f, 130, 2, 2, 6, 0);
            FUN_0018b780(&D_005ECC08, 29, 44, 135, 162, 34, 30, 135, 9.730556f, 43.223427f, 11.480331f, 130, 2, 2, 6, 0);
            FUN_00388970(D_005ECC60);
            FUN_00177078(D_005EDC60, D_003D1F30, D_003D1F40);
            FUN_00177078(D_005EDC70, D_003D1F30, D_003D1F50);
            FUN_00177078(D_005EDC80, D_003D1F30, D_003D1F60);
            CTORS(E20, D_005EDD00, 0x100, FUN_003888d0)
            CTORS(E24, D_005EFD00, 0x200, FUN_003888e8)
            FUN_0018b780(&D_005F4500, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 2, 0, 0, 0);
            CTORS(E1038, D_005F4558, 0x10, FUN_00388910)
            CTORS(E734, D_006048D8, 0x28, FUN_00191f90)
        } else {
            FUN_0017c738(&D_003FAFA0, 2);
        }
    }
}
