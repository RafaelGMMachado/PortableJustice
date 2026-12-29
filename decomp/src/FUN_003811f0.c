#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { s32 x, y, z; } V3;

typedef struct O3811f0 {
    V3 v[7];
    char f54[0x30];
} O3811f0;

extern void lib_memset(void *, s32, s32);

static inline void v3_zero(V3 *p) {
    p->x = 0;
    p->y = 0;
    p->z = 0;
}

O3811f0 *FUN_003811f0(O3811f0 *o) {
    v3_zero(&o->v[0]);
    v3_zero(&o->v[1]);
    v3_zero(&o->v[2]);
    v3_zero(&o->v[3]);
    v3_zero(&o->v[4]);
    v3_zero(&o->v[5]);
    v3_zero(&o->v[6]);
    lib_memset(o->f54, 0, 0x30);
    return o;
}
