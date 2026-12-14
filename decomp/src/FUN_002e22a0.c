/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FBC58, 4");
asm(".extern D_003FBC5C, 4");
asm(".extern D_003FBC60, 4");
asm(".extern D_003FBC64, 4");
asm(".extern D_003FBC68, 4");
asm(".extern D_003FBC6C, 4");
asm(".extern D_003FBC70, 4");
asm(".extern D_003FBC74, 4");
asm(".extern D_003FBC78, 4");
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
extern struct O D_006CBF48, D_006CBFA0, D_006CBFF8, D_006CC050;
extern int D_003FBC58;
extern V3 D_006CC0A8;
extern f32 D_003FBC6C, D_003FBC70, D_003FBC78;
extern s32 D_003FBC74;
extern f32 D_003FBC5C, D_003FBC60, D_003FBC64, D_003FBC68;

void FUN_002e22a0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBC58);
            D_003FBC5C = 48.0f;
            D_003FBC60 = 84.0f;
            D_003FBC64 = 360.0f;
            D_003FBC68 = 132.0f;
            FUN_0018b780(&D_006CBF48, 0, 0, 0, 163, 0, 0, 0, 50.0f, 150.0f, 0.0f, 10, 3, 0, 6, 0);
            FUN_0018b780(&D_006CBFA0, 255, 255, 255, 71, 255, 255, 255, 0.0f, 150.0f, 0.0f, -38, 3, 0, 6, 0);
            FUN_0018b780(&D_006CBFF8, 255, 255, 255, 28, 230, 230, 230, 0.0f, 150.0f, 0.0f, -12, 3, 0, 6, 0);
            FUN_0018b780(&D_006CC050, 255, 255, 255, 10, 255, 255, 255, 15.0f, 15.0f, 0.0f, 20, 3, 0, 6, 0);
            {
                f32 k = 60.0f;

                v3_set(&D_006CC0A8, 120.0f, -k, -17.0f);
                D_003FBC6C = 180.0f;
                D_003FBC70 = k;
                D_003FBC74 = 60;
                D_003FBC78 = 72.0f;
            }
        } else {
            FUN_0017c738(&D_003FBC58, 2);
        }
    }
}
