/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
#include "../include/function_names.h"
asm(".extern D_003FB148, 4");
asm(".extern D_003FB14C, 4");
asm(".extern D_003FB150, 4");
asm(".extern D_003FB154, 4");
asm(".extern D_003FB158, 4");
asm(".extern D_003FB160, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* construção e destruição de vetor, como o g++ 2.95 gera */
#define CTORS(T, arr, n, f) { T *p = arr; int i; for (i = (n) - 1; i != -1; i--) { f(p); p++; } }
#define DTORS(T, arr, n, call) if (arr) { T *p = (T *)(arr) + (n); while (p != (T *)(arr)) { p--; call; } }

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
struct O { int pad; int a; int b; char rest[0x4C]; };
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);
typedef struct I3 { s32 a, b, c; } I3;
static inline void i3_ctor(I3 *p) { p->a = 0; p->b = 0; p->c = 0; }
typedef struct EA0 { u8 b[0xA0]; } EA0;
typedef struct E44 { u8 b[0x44]; } E44;
typedef struct E30 { u8 b[0x30]; } E30;
typedef struct E10 { u8 b[0x10]; } E10;
extern struct O D_006BF0B0, D_006BF108, D_006BFD60;
extern int D_003FB148;
extern f32 D_003FB14C, D_003FB150;
extern s32 D_003FB154, D_003FB158, D_003FB160, D_003FB164;
extern char D_006BC800[0x30], D_006BC830[0x40], D_006BC870[0x40], D_006BC8B0[0x40];
extern I3 D_006BC8F0, D_006BC900, D_006BEF50, D_006BEFC0[6], D_006BF068[6];
extern EA0 D_006BC910[0x10];
extern E44 D_006BD310[0x10];
extern E30 D_006BD750[0x80], D_006BF160[0x40];
extern E10 D_006BEF60[6], D_006BF008[6];
extern void *lib_memset(void *, int, int);
extern void FUN_001bde48(EA0 *);
extern void FUN_001bde78(E44 *);
extern void FUN_001bdea8(E44 *, int);
extern void FUN_001bdef8(E10 *);
extern void FUN_0038d040(E30 *);
extern void FUN_0038d070(E30 *, int);
extern void FUN_0038d0b8(E30 *);
extern void FUN_0038d0f8(E30 *, int);

void FUN_001bdf10(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB148);
            D_003FB14C = 48.0f;
            D_003FB150 = 84.0f;
            lib_memset(D_006BC800, 0, 0x30);
            lib_memset(D_006BC830, 0, 0x40);
            lib_memset(D_006BC870, 0, 0x40);
            lib_memset(D_006BC8B0, 0, 0x40);
            i3_ctor(&D_006BC8F0);
            i3_ctor(&D_006BC900);
            CTORS(EA0, D_006BC910, 0x10, FUN_001bde48)
            CTORS(E44, D_006BD310, 0x10, FUN_001bde78)
            D_003FB154 = 0x808080;
            D_003FB158 = 0x808080;
            CTORS(E30, D_006BD750, 0x80, FUN_0038d040)
            D_003FB160 = 0;
            D_003FB164 = 0;
            i3_ctor(&D_006BEF50);
            CTORS(E10, D_006BEF60, 6, FUN_001bdef8)
            CTORS(I3, D_006BEFC0, 6, i3_ctor)
            CTORS(E10, D_006BF008, 6, FUN_001bdef8)
            CTORS(I3, D_006BF068, 6, i3_ctor)
            FUN_0018b780(&D_006BF0B0, 70, 70, 150, 50, 60, 60, 170, 10.68f, 8.55f, -60.03f, 230, 3, 2, 0, 0);
            FUN_0018b780(&D_006BF108, 50, 50, 100, 100, 170, 200, 250, 1.0f, 10.0f, 0.0f, 0, 1, 1, 7, 0);
            CTORS(E30, D_006BF160, 0x40, FUN_0038d0b8)
            FUN_0018b780(&D_006BFD60, 130, 130, 130, 0, 100, 100, 100, 5.0f, 5.0f, 1.0f, 205, 3, 1, 4, 0);
        } else {
            DTORS(E30, D_006BF160, 0x40, FUN_0038d0f8(p, 0))
            DTORS(E30, D_006BD750, 0x80, FUN_0038d070(p, 0))
            DTORS(E44, D_006BD310, 0x10, FUN_001bdea8(p, 0))
            FUN_0017c738(&D_003FB148, 2);
        }
    }
}
