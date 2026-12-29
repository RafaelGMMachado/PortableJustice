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

/* std::__unguarded_partition (STL da SGI). */
V3 *FUN_0038a3e8(V3 *first, V3 *last, V3 *pivot, s32 cmp)
{
    V3 v;
    V3 *vp = &v;
    v = *pivot;
    for (;;) {
        V3 t;
        while (less(first, vp))
            first++;
        last--;
        while (less(vp, last))
            last--;
        if (!(first < last))
            return first;
        t = *first;
        *first = *last;
        *last = t;
        first++;
    }
}
