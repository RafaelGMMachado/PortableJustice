/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
#include "../include/function_names.h"
asm(".extern D_003FA888, 4");
asm(".extern D_003FA890, 4");
asm(".extern D_003FA898, 4");
asm(".extern D_003FA8A0, 4");
asm(".extern D_003FA8A8, 4");
asm(".extern D_003FA8B0, 4");
asm(".extern D_003FA8B8, 4");
asm(".extern D_003FA8C0, 4");
asm(".extern D_003FA8C8, 4");
asm(".extern D_003FA8D0, 4");
asm(".extern D_003FA8D8, 4");
asm(".extern D_003FA8E0, 4");
asm(".extern D_003FA8E8, 4");
asm(".extern D_003FA8F0, 4");
asm(".extern D_003FA8F8, 4");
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
struct P { int a; int b; };
extern int D_003FA888;
extern struct P D_003FA890, D_003FA898, D_003FA8A0, D_003FA8A8, D_003FA8B0, D_003FA8B8, D_003FA8C0, D_003FA8C8, D_003FA8D0, D_003FA8D8, D_003FA8E0, D_003FA8E8, D_003FA8F0, D_003FA8F8;
extern const char D_003C9648[], D_003C9658[], D_003C9668[], D_003C9678[], D_003C9688[], D_003C9698[], D_003C96B0[], D_003C96C8[], D_003C96D8[], D_003C96E8[], D_003C9700[], D_003C9710[], D_003C9728[], D_003C9740[];
extern void FUN_00100648(), FUN_001006d0(), FUN_00100710(), FUN_00100750(), FUN_00100788(), FUN_001007e0(), FUN_00100858(), FUN_001008c0(), FUN_001008e8(), FUN_00100910(), FUN_00100a78(), FUN_00100ac0(), FUN_00100af8(), FUN_00100b80();
extern struct O D_003FC960, D_003FC9B8, D_003FCA10;
extern V3 D_003FCA68, D_003FCA78, D_003FCA88, D_003FCA98, D_003FCAA8;
extern char D_003FCAB8[0x24];
extern void *lib_memset(void *, int, int);
extern void FUN_0019dca8(struct P *, const char *, void (*)());

void FUN_00104a30(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FA888);
            FUN_0019dca8(&D_003FA890, D_003C9648, FUN_00100648);
            FUN_0019dca8(&D_003FA898, D_003C9658, FUN_001006d0);
            FUN_0019dca8(&D_003FA8A0, D_003C9668, FUN_00100710);
            FUN_0019dca8(&D_003FA8A8, D_003C9678, FUN_00100750);
            FUN_0019dca8(&D_003FA8B0, D_003C9688, FUN_00100788);
            FUN_0019dca8(&D_003FA8B8, D_003C9698, FUN_001007e0);
            FUN_0019dca8(&D_003FA8C0, D_003C96B0, FUN_00100858);
            FUN_0019dca8(&D_003FA8C8, D_003C96C8, FUN_001008c0);
            FUN_0019dca8(&D_003FA8D0, D_003C96D8, FUN_001008e8);
            FUN_0019dca8(&D_003FA8D8, D_003C96E8, FUN_00100910);
            FUN_0019dca8(&D_003FA8E0, D_003C9700, FUN_00100a78);
            FUN_0019dca8(&D_003FA8E8, D_003C9710, FUN_00100ac0);
            FUN_0019dca8(&D_003FA8F0, D_003C9728, FUN_00100af8);
            FUN_0019dca8(&D_003FA8F8, D_003C9740, FUN_00100b80);
            FUN_0018b780(&D_003FC960, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 2, 0);
            FUN_0018b780(&D_003FC9B8, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 2, 0);
            FUN_0018b780(&D_003FCA10, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 2, 0);
            v3_set(&D_003FCA68, 0.0f, 0.0f, 0.0f);
            v3_set(&D_003FCA78, 0.0f, 0.0f, 0.0f);
            v3_set(&D_003FCA88, 0.0f, 0.0f, 0.0f);
            v3_set(&D_003FCA98, 0.0f, 0.0f, 0.0f);
            v3_set(&D_003FCAA8, 0.0f, 0.0f, 0.0f);
            lib_memset(D_003FCAB8, 0, 0x24);
        } else {
            FUN_0017c738(&D_003FA888, 2);
        }
    }
}
