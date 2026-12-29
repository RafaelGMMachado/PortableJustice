/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
#include "../include/function_names.h"
asm(".extern D_003FAFB8, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern int D_003FAFB8;
extern struct A { int a[4]; } D_00667880, D_006678D8;
extern char D_003D2070[], D_003D2090[];
extern void ScratchPadMemPool_construct(struct A *, char *, int, int, int);
extern void MemPool_construct(struct A *, char *, int, int, int);
extern void MemPool_destroy(struct A *, int);
extern void ScratchPadMemPool_v1(struct A *, int);

void FUN_001965a8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAFB8);
            ScratchPadMemPool_construct(&D_00667880, D_003D2070, 0x40, 0xF1, 1);
            MemPool_construct(&D_006678D8, D_003D2090, 8, 0x1E0, 1);
        } else {
            MemPool_destroy(&D_006678D8, 2);
            ScratchPadMemPool_v1(&D_00667880, 2);
            FUN_0017c738(&D_003FAFB8, 2);
        }
    }
}
