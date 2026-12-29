/* FUN_00192710: a unidade pode ocupar a area circular em volta dela na grade? Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct Grid {
    char p0[0x30];
    s32 w;              /* 0x30 */
    s32 h;              /* 0x34 */
    s32 *cells;         /* 0x38 */
} Grid;

typedef struct Unit {
    char p0[0xC];
    s16 x;              /* 0xC */
    s16 y;              /* 0xE */
    s32 cell;           /* 0x10 */
} Unit;

extern Grid *D_003F7368;
asm(".extern D_003F7EBC, 4");
asm(".extern D_003F7EC0, 4");
asm(".extern D_003F7EC4, 4");
extern s32 D_003F7EBC;
extern s32 D_003F7EC0;
extern s32 D_003F7EC4;
extern s32 D_003FAA60;

static inline void to_xy(s32 cell, s32 *x, s32 *y)
{
    s32 w = D_003F7368->w;

    *x = cell % w;
    *y = cell / w;
}

static inline s32 to_cell(s32 x, s32 y)
{
    return D_003F7368->w * y + x;
}

static inline s32 within(s32 v, s32 c, s32 lo, s32 hi)
{
    s32 r = 0;

    if (v >= c + lo)
        r = v <= c + hi;
    return r;
}

s32 FUN_00192710(void *self, Unit *u, s32 goal, u16 mask)
{
    s32 x;
    s32 y;
    s32 ux = u->x;
    s32 uy = u->y;
    s32 lo;
    s32 hi;
    s32 cell;

    if (ux < 0 || uy < 0 || ux >= D_003F7368->w || uy >= D_003F7368->h)
        return 0;
    lo = -(D_003F7EBC / 2);
    hi = D_003F7EBC + lo - 1;
    cell = u->cell;
    for (x = lo; x <= hi; x++) {
        for (y = lo; y <= hi; y++) {
            s32 cx;
            s32 cy;
            s32 idx;
            s32 c;

            if (x * x + y * y > D_003F7EC4)
                continue;
            {
                Grid *g = D_003F7368;
                s32 w = g->w;   /* lido antes de to_xy: o w do inline vira copia deste */

                to_xy(cell, &cx, &cy);
                cx += x;
                cy += y;
                idx = to_cell(cx, cy);
                if (idx < 0 || idx >= w * g->h)
                    return 0;
                c = g->cells[idx];
            }
            if (!(D_003FAA60 & 0x400) && !(c & 0xFF) && idx != goal)
                return 0;
            if (c & 0xFF000000)
                return 0;
            if ((u8)(c >> 16) & ~mask) {
                s32 gx = goal % D_003F7368->w;
                s32 gy = goal / D_003F7368->w;
                s32 l = -(D_003F7EC0 / 2);
                s32 h = D_003F7EC0 + l - 1;
                s32 inx = within(cx, gx, l, h);
                s32 iny = within(cy, gy, l, h);

                if (!inx || !iny)
                    return 0;
            }
        }
    }
    return 1;
}
