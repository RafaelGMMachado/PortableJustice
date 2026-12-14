/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FBC20, 4");
asm(".extern D_003FBC24, 4");
asm(".extern D_003FBC28, 4");
asm(".extern D_003FBC2C, 4");
asm(".extern D_003FBC30, 4");
asm(".extern D_003FBC34, 4");
asm(".extern D_003FBC38, 4");
asm(".extern D_003FBC3C, 4");
asm(".extern D_003FBC40, 4");
asm(".extern D_003FBC44, 4");
asm(".extern D_003FBC48, 4");
asm(".extern D_003FBC4C, 4");
asm(".extern D_003FBC50, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* construção e destruição de vetor, como o g++ 2.95 gera */
#define CTORS(T, arr, n, f) { T *p = arr; int i; for (i = (n) - 1; i != -1; i--) { f(p); p++; } }
#define DTORS(T, arr, n, call) if (arr) { T *p = (T *)(arr) + (n); while (p != (T *)(arr)) { p--; call; } }

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
struct O { int pad; int a; int b; char rest[0x4C]; };
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
extern struct O D_006CBE40, D_006CBE98, D_006CBEF0;
extern int D_003FBC20;
extern V3 D_006CBE20, D_006CBE30;
extern f32 D_003FBC24, D_003FBC28, D_003FBC2C, D_003FBC30, D_003FBC34, D_003FBC38;
extern s32 D_003FBC3C, D_003FBC40, D_003FBC44, D_003FBC48, D_003FBC4C;
extern f32 D_003FBC50;

void FUN_002df690(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBC20);
            D_003FBC24 = 48.0f;
            D_003FBC28 = 84.0f;
            D_003FBC2C = 360.0f;
            D_003FBC30 = 132.0f;
            D_003FBC34 = 120.0f;
            D_003FBC38 = 360.0f;
            D_003FBC3C = 120;
            D_003FBC40 = 130;
            D_003FBC44 = 130;
            D_003FBC48 = 140;
            D_003FBC4C = 140;
            D_003FBC50 = 7.2000003f;
            D_006CBE20.x = -150.0f; D_006CBE20.y = 60.0f; D_006CBE20.z = 0.0f;
            D_006CBE30.x = -186.0f; D_006CBE30.y = 60.0f; D_006CBE30.z = 35.0f;
            FUN_0018b780(&D_006CBE40, 119, 43, 26, 32, 209, 127, 126, 70.0f, 140.0f, 0.0f, 14, 0, 1, 6, 0);
            FUN_0018b780(&D_006CBE98, 125, 157, 255, 101, 116, 154, 255, 0.0f, 80.0f, 0.0f, 0, 2, 1, 6, 0);
            FUN_0018b780(&D_006CBEF0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 6, 0);
        } else {
            FUN_0017c738(&D_003FBC20, 2);
        }
    }
}
