/* std::__introsort_loop (STL da SGI) sobre V3, ordenando por x e, quando x é quase igual, por y. */
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

extern void FUN_0038a2b8(V3 *first, V3 *middle, V3 *last, V3 *tag, s32 cmp);
extern V3 *FUN_0038a3e8(V3 *first, V3 *last, V3 *pivot, s32 cmp);

static inline s32 less(V3 *a, V3 *b)
{
    s32 r;
    if (__builtin_fabsf(a->x - b->x) < 0.01f)
        r = a->y < b->y;
    else
        r = a->x < b->x;
    return r;
}

static inline V3 *median(V3 *a, V3 *b, V3 *c)
{
    if (less(a, b)) {
        if (less(b, c))
            return b;
        else if (less(a, c))
            return c;
        else
            return a;
    } else if (less(a, c))
        return a;
    else if (less(b, c))
        return c;
    else
        return b;
}

void FUN_0038a520(V3 *first, V3 *last, V3 *tag, s32 depth, s32 cmp)
{
    while (last - first > 16) {
        V3 pivot;
        V3 *cut;

        if (depth == 0) {
            FUN_0038a2b8(first, last, last, 0, 0);
            return;
        }
        --depth;
        pivot = *median(first, first + (last - first) / 2, last - 1);
        cut = FUN_0038a3e8(first, last, &pivot, 0);
        FUN_0038a520(cut, last, 0, depth, 0);
        last = cut;
    }
}
