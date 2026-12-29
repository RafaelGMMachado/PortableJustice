#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct O1e0188 {
    char pad0[0x94];
    V3 p94;
    char pad1[0x130 - 0x94 - 12];
    V3 p130;
    char pad2[0x15C - 0x130 - 12];
    s32 state;
    s32 count;
} O1e0188;

static inline void v3_sub(V3 *d, V3 *a, V3 *b) {
    d->y = a->y - b->y;
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

void FUN_001e0188(O1e0188 *o) {
    V3 d;
    s32 s = o->state;
    if ((u32)(s - 1) < 2U || s == 4) {
        V3 *p1 = &o->p130;
        V3 *p2 = &o->p94;
        v3_sub(&d, p1, p2);
        if (d.x * d.x + d.y * d.y < 5.0f) {
            o->count = o->count + 1;
            return;
        }
    }
    o->count = 0;
}
