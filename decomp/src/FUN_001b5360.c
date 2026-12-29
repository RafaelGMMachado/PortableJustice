/* Coleta os itens da grade que cruzam um retangulo, sem repetir, ate max-1. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 minX, minY, maxX, maxY; s32 mark; s32 pad; u16 flags; u8 pad2[0x12]; } Item;
typedef struct { u8 pad[8]; s32 ox, oy, w, h; s16 **cells; s32 pad1; Item *items; } Grid;

extern s32 D_003F8578;
asm(".extern D_003F8578, 4");
extern f32 lib_floorf(f32);

void world_find_in_rect(Grid *g, Item **out, s32 max, f32 minX, f32 minY, f32 maxX, f32 maxY)
{
    s32 x0 = lib_floorf(minX * 0.00625f);
    s32 y0 = lib_floorf(minY * 0.00625f);
    s32 x1 = lib_floorf(maxX * 0.00625f);
    s32 y1 = lib_floorf(maxY * 0.00625f);
    s32 n, x, y;

    y1 -= g->oy;
    x0 -= g->ox;
    x1 -= g->ox;
    if (x1 > g->w - 1)
        x1 = g->w - 1;
    if (x0 < 0)
        x0 = 0;
    if (y1 > g->h - 1)
        y1 = g->h - 1;
    y0 -= g->oy;
    if (y0 < 0)
        y0 = 0;
    n = 0;
    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            s16 *list = g->cells[y * g->w + x];

            if (*list != -1) {
                s16 *p = list;
                do {
                    Item *it = &g->items[*p];

                    if (it->mark != D_003F8578 && !(it->flags & 2) && !(maxX < it->minX) &&
                        !(maxY < it->minY) && !(it->maxX < minX) && !(it->maxY < minY)) {
                        it->mark = D_003F8578;
                        out[n++] = it;
                        if (n == max - 1) {
                            out[n] = 0;
                            return;
                        }
                    }
                    p++;
                } while (*p != -1);
            }
        }
    }
    out[n] = 0;
}
