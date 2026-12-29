/* FUN_001b6540: busca de caminho numa grade (frente de onda com 4 filas circulares, passo reto custa 2 e
 * diagonal 3). Devolve 1 com o caminho em out, 0 sem caminho e -1 se o tempo do quadro acabou.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F857C, 1");
asm(".extern D_003F8580, 4");
#include "../include/common.h"

#define T0_COUNT (*(volatile u32 *)(__PTRDIFF_TYPE__)0x10000000) /* contador do timer 0 do EE */

typedef struct V2 { f32 x, y; } V2;
typedef struct Pt { s32 x, y; } Pt;
typedef struct SPt { s16 x, y; } SPt;

typedef struct Grid {
    char p0[0x28];
    s32 x0;         /* 0x28 */
    s32 y0;         /* 0x2C */
    s32 w;          /* 0x30 */
    s32 h;          /* 0x34 */
    s32 *cells;     /* 0x38 */
} Grid;

extern s8 D_003F857C;
extern s32 D_003F8580;
extern s32 D_003FB17C;
extern s32 D_006BFDB8[4][512];
extern s32 D_006C1DB8[4];

static inline void v2_set(V2 *r, f32 x, f32 y) { r->x = x; r->y = y; }
static inline s32 is_closed(s32 v, s32 k) { return !((v >> k) & 1); }
static inline s32 is_seen(s32 v) { return (v & 0xFF00) != 0; }
static inline s32 is_busy(s32 v) { return (v & 0xFFFF0000) != 0; }

s32 route_search(Grid *g, s32 (*cb)(V2 *), Pt *out, s32 max, s32 force)
{
    if (D_003F857C) {
        s32 w = g->w;
        s32 *cells = g->cells;
        s32 found = 0;
        s32 empty = 0;
        s32 dir[8] = { -1 - w, -w, 1 - w, 1, w + 1, w, w - 1, -1 };
        V2 t, a, b;
        SPt path[256];

        do {
            s32 n;
            s32 *q;

            n = D_006C1DB8[D_003FB17C % 4];
            q = D_006BFDB8[D_003FB17C % 4];
            D_006C1DB8[D_003FB17C % 4] = 0;
            if (++D_003F8580 > 80)
                n = 0;
            if (n == 0) {
                if (++empty >= 5)
                    break;
                D_003FB17C++;
                continue;
            }
            empty = 0;
            {
                s32 i;
                s32 cnt = D_006C1DB8[(D_003FB17C + 2) % 4];
                s32 *nq = D_006BFDB8[(D_003FB17C + 2) % 4];
                for (i = 0; i < n; i++) {
                    s32 v = cells[q[i]];
                    s32 d = v >> 8;
                    s32 m = d - 1;

                    if (!(d & 1) && !is_closed(v, m)) {
                        s32 p = q[i] + dir[m];

                        if (!is_seen(cells[p]) && !is_busy(cells[p])) {
                            cells[p] |= d << 8;
                            if (cnt < 512) {
                                nq[cnt++] = p;
                                v2_set(&t, (f32)(p % w + g->x0) * 24.0f, (f32)(p / w + g->y0) * 24.0f);
                                a = t;
                                if (cb(&a)) {
                                    found = p + 1;
                                    break;
                                }
                            }
                        }
                    }
                }
                D_006C1DB8[(D_003FB17C + 2) % 4] = cnt;
            }
            {
                s32 i;
                s32 cnt = D_006C1DB8[(D_003FB17C + 3) % 4];
                s32 *nq = D_006BFDB8[(D_003FB17C + 3) % 4];
                for (i = 0; i < n; i++) {
                    s32 v = cells[q[i]];
                    s32 k;

                    for (k = 0; k < 8; k++) {
                        if (!is_closed(v, k)) {
                            s32 p = q[i] + dir[k];

                            if (!is_seen(cells[p]) && !is_busy(cells[p])) {
                                cells[p] |= (k + 1) << 8;
                                if (cnt < 512) {
                                    nq[cnt++] = p;
                                    v2_set(&t, (f32)(p % w + g->x0) * 24.0f, (f32)(p / w + g->y0) * 24.0f);
                                    b = t;
                                    if (cb(&b)) {
                                        found = p + 1;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
                D_006C1DB8[(D_003FB17C + 3) % 4] = cnt;
            }
            D_003FB17C++;
            if (found == 0 && force == 0 && T0_COUNT >= 7513)
                return -1;
        } while (found == 0);
        if (found) {
            s32 n = 0;
            u8 k = 0;
            s32 c = found - 1;
            s32 i;

            for (;;) {
                s32 d;

                path[k].x = (c % w + g->x0) * 24;
                path[k].y = (c / w + g->y0) * 24;
                k++;
                n++;
                d = (cells[c] >> 8) - 1;
                if (d < 8)
                    c -= dir[d];
                else
                    break;
            }
            for (i = 0; i < max - 1 && --n != -1; i++) {
                k--;
                out[i].x = path[k].x;
                out[i].y = path[k].y;
            }
            out[i].x = -1;
            out[i].y = -1;
            return 1;
        }
        if (max > 0) {
            out[0].x = -1;
            out[0].y = -1;
        }
    }
    return 0;
}
