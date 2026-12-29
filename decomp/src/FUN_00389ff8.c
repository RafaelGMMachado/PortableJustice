#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

static inline s32 less(V3 *a, V3 *b)
{
    s32 r;
    if (__builtin_fabsf(a->x - b->x) < 0.01f)
        r = a->y < b->y;
    else
        r = a->x < b->x;
    return r;
}

extern void FUN_00389ed8(V3 *heap, s32 n, s32 top, V3 *val, s32 cmp);

/* std::__adjust_heap (STL da SGI). */
void FUN_00389ff8(V3 *first, s32 hole, s32 len, V3 *val, s32 cmp)
{
    V3 v;
    V3 *vp = &v;
    s32 top = hole;
    s32 child = 2 * hole + 2;
    v = *val;
    while (child < len) {
        if (less(&first[child], &first[child - 1]))
            child--;
        first[hole] = first[child];
        hole = child;
        child = 2 * (child + 1);
    }
    if (child == len) {
        first[hole] = first[child - 1];
        hole = child - 1;
    }
    FUN_00389ed8(first, hole, top, vp, 0);
}
