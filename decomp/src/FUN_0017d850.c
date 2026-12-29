#include "../include/common.h"

/* FUN_0017d850: une as caixas (min/max) do quadro atual cujos bits estao ligados na mascara. */
typedef struct { s16 v[6]; u8 pad[4]; } Box;
void FUN_0017d850(char *self, s64 mask, s32 *minx, s32 *miny, s32 *minz, s32 *maxx, s32 *maxy, s32 *maxz)
{
    s32 n = *(s8 *)(self + 0x4A);
    Box *b = (Box *)(self + 104 + *(s8 *)(self + 0x64) * (n + 1) * 4);
    s32 x0 = 100000, y0 = 100000, z0 = 100000;
    s32 x1 = -100000, y1 = -100000, z1 = -100000;
    s32 i = n - 1;

    while (i >= 0 && mask) {
        i--;
        if (!(((s32)mask ^ 1) & 1)) {
            if (b->v[0] < x0) x0 = b->v[0];
            if (b->v[1] < y0) y0 = b->v[1];
            if (b->v[2] < z0) z0 = b->v[2];
            if (x1 < b->v[3]) x1 = b->v[3];
            if (y1 < b->v[4]) y1 = b->v[4];
            if (z1 < b->v[5]) z1 = b->v[5];
        }
        mask >>= 1;
        b++;
    }
    *minx = x0;
    *miny = y0;
    *minz = z0;
    *maxx = x1;
    *maxy = y1;
    *maxz = z1;
}
