#include "../include/common.h"

s32 FUN_001487c0(const u16 *a, const u16 *b)
{
    if (a == 0) {
        return b == 0 ? 0 : -1;
    }
    if (b == 0) {
        return 1;
    }
    {
    s32 x, y;

    while ((x = *a) != 0 && (y = *b) != 0) {
        u16 c = x;
        u16 d = y;

        if (d < c) {
            return 1;
        }
        if (c < d) {
            return -1;
        }
        a++;
        b++;
    }
    }
    if (*a == *b) {
        return 0;
    }
    return *a > *b ? 1 : -1;
}
