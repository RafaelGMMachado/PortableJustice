/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
#include "../include/function_names.h"
asm(".extern D_003FAEE8, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* construção e destruição de vetor, como o g++ 2.95 gera */
#define CTORS(T, arr, n, f) { T *p = arr; int i; for (i = (n) - 1; i != -1; i--) { f(p); p++; } }
#define DTORS(T, arr, n, call) if (arr) { T *p = (T *)(arr) + (n); while (p != (T *)(arr)) { p--; call; } }

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
typedef struct Heap Heap;
typedef struct VE { s16 d, i; void (*f)(void *, int); } VE;
struct Heap { u8 b[0x44]; VE *vt; };
extern int D_003FAEE8;
extern Heap D_005CE3C0[11];
extern void MemPool_construct(Heap *, char *, int, int, int);
extern char D_003D15B0[], D_003D15C0[], D_003D15D0[], D_003D15E0[], D_003D15F0[], D_003D1600[], D_003D1610[], D_003D1620[], D_003D1630[], D_003D1640[], D_003D1650[];

static inline void heap_dtor(Heap *p) { VE *e = &p->vt[1]; e->f((char *)p + e->d, 0); }

void FUN_0017c838(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAEE8);
            {
                Heap *p = D_005CE3C0;

                MemPool_construct(p, D_003D15B0, 0x8, 0x15E, 0x40);
                p++;
                MemPool_construct(p, D_003D15C0, 0x20, 0x258, 0x40);
                p++;
                MemPool_construct(p, D_003D15D0, 0x40, 0x1000, 0x40);
                p++;
                MemPool_construct(p, D_003D15E0, 0x80, 0x514, 0x40);
                p++;
                MemPool_construct(p, D_003D15F0, 0xC0, 0x32, 0x40);
                p++;
                MemPool_construct(p, D_003D1600, 0x100, 0x190, 0x40);
                p++;
                MemPool_construct(p, D_003D1610, 0x180, 0x1DA, 0x40);
                p++;
                MemPool_construct(p, D_003D1620, 0x200, 0x80, 0x40);
                p++;
                MemPool_construct(p, D_003D1630, 0x280, 0x78, 0x40);
                p++;
                MemPool_construct(p, D_003D1640, 0x300, 0x10, 0x40);
                p++;
                MemPool_construct(p, D_003D1650, 0x400, 0x1A, 0x40);
            }
        } else {
            DTORS(Heap, D_005CE3C0, 11, heap_dtor(p))
            FUN_0017c738(&D_003FAEE8, 2);
        }
    }
}
