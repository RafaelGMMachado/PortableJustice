/* FUN_001b5000: altura do chao num ponto: percorre as pecas da celula da grade que contem
 * o ponto, leva o ponto ao referencial de cada peca e le o mapa de alturas. Devolve 0 se
 * nada cobre o ponto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;

struct HM {
    char p0[0x40];
    s32 ox;         /* 0x40 */
    s32 oy;         /* 0x44 */
    s32 w;          /* 0x48 */
    s32 h;          /* 0x4C */
    s16 minh;       /* 0x50 */
    s16 maxh;       /* 0x52 */
    u16 data[1];    /* 0x54 */
};

struct Cell {
    s16 minx;       /* 0x00 */
    s16 miny;       /* 0x02 */
    s16 maxx;       /* 0x04 */
    s16 maxy;       /* 0x06 */
    char p8[4];
    struct HM *hm;  /* 0x0C */
    u16 flags;      /* 0x10 */
    char p12[2];
    s32 x;          /* 0x14 */
    s32 y;          /* 0x18 */
    s32 base;       /* 0x1C */
    s16 c;          /* 0x20 */
    s16 s;          /* 0x22 */
};

typedef struct Grid {
    char p0[8];
    s32 ox;               /* 0x08 */
    s32 oy;               /* 0x0C */
    s32 w;                /* 0x10 */
    s32 h;                /* 0x14 */
    s16 **lists;          /* 0x18 */
    char p1C[4];
    struct Cell *cells;   /* 0x20 */
} Grid;

extern f32 lib_floorf(f32);

static inline void v2set(V2 *v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

f32 FUN_001b5000(Grid *self, V3 *pos) {
    V3 p;
    V3 *pp = &p;
    s32 cx, cy;

    p = *pos;
    cx = lib_floorf(p.x * 0.00625f);
    cy = lib_floorf(p.y * 0.00625f);
    cx -= self->ox;
    cy -= self->oy;
    if (cx >= 0 && cy >= 0 && cx < self->w && cy < self->h) {
        s16 *list = self->lists[cy * self->w + cx];
        s32 best = -1000000;
        s32 i;

        for (i = 0; list[i] != -1; i++) {
            struct Cell *c = &self->cells[list[i]];
            struct HM *hm;
            V2 d, loc;
            f32 cs, sn;
            s32 gx, gy, ox, oy, w, ix, iy;

            if (c->flags & 2)
                continue;
            if (pp->x < (f32)c->minx)
                continue;
            if (pp->y < (f32)c->miny)
                continue;
            if ((f32)c->maxx < pp->x)
                continue;
            if ((f32)c->maxy < pp->y)
                continue;
            hm = c->hm;
            v2set(&d, pp->x - (f32)c->x, pp->y - (f32)c->y);
            cs = (f32)c->c * 3.0518509e-05f;
            sn = (f32)c->s * 3.0518509e-05f;
            loc.x = 0.0f;
            loc.y = 0.0f;
            if (c->flags & 1) {
                v2set(&loc, d.x * cs + d.y * sn, d.x * sn - d.y * cs);
            } else {
                v2set(&loc, d.x * cs + d.y * sn, -d.x * sn + d.y * cs);
            }
            loc.x *= 0.25f;
            loc.y *= 0.25f;
            gx = lib_floorf(loc.x);
            gy = lib_floorf(loc.y);
            ox = hm->ox;
            oy = hm->oy;
            w = hm->w;
            iy = gy - oy;
            if (iy >= 0 && iy <= hm->h - 1) {
                ix = gx - ox;
                if (ix >= 0 && ix <= w - 1) {
                    s32 h = ((s16)hm->data[iy * w + ix] >> 4) + c->base;

                    if (best < h)
                        best = h;
                }
            }
        }
        if (best >= -100000) {
            return (f32)best;
        }
    }
    return 0.0f;
}
