#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *, s32); } VEnt;
typedef struct Obj { VEnt *vt; char pad4[0x1F8]; } Obj;
extern Obj D_006C3380[2];

static inline void obj_destroy(Obj *o, s32 flags) {
    VEnt *e = &o->vt[17];
    e->fn((char *)o + e->delta, flags);
}

void FUN_001e36a0(void) {
    if (D_006C3380) {
        Obj *p = D_006C3380 + 2;
        while (p != D_006C3380) {
            p--;
            obj_destroy(p, 0);
        }
    }
}
