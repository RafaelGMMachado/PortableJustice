/* FUN_00195a90: marca (on) ou desmarca a mascara `bits` nas celulas da grade em volta de `pos` com raio `r`.
 * Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct Dirs { s32 v[8]; } Dirs;
typedef struct Grid {
    char p0[0x28];
    s32 ox, oy;             /* 0x28 */
    s32 w, h;               /* 0x30 */
    u32 *cell;              /* 0x38 */
} Grid;

extern Grid *D_003F7368;
extern const Dirs D_003D1F98, D_003D1FB8;   /* os 8 vizinhos: dx e dy */
extern f32 sqrtf(f32);
extern s32 FUN_00192570(f32, V2 *, s32 *, s32 *);
extern V2 *FUN_00192460(V2 *, s32, s32);

static inline void v2_set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }

static inline f32 v2_dist(const V2 *a, const V2 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;

    return sqrtf(x * x + y * y);
}

static inline void mark(s32 i, u16 bits, s32 on)
{
    if (on)
        D_003F7368->cell[i] |= bits << 16;
    else
        D_003F7368->cell[i] &= ~(bits << 16);
}

static inline s32 cell_index(s32 x, s32 y) { return x + y * D_003F7368->w; }

void FUN_00195a90(V2 *pos, f32 r, u16 bits, s32 on)
{
    s32 cx = 0, cy = 0;

    mark(FUN_00192570(r, pos, &cx, &cy), bits, on);
    if (bits & 0x10) {
        Dirs dx = D_003D1F98;
        Dirs dy = D_003D1FB8;
        V2 p, t;
        s32 i;

        v2_set(&p, 0.0f, 0.0f);
        for (i = 0; i < 8; i++) {
            FUN_00192460(&t, cx + dx.v[i], cy + dy.v[i]);
            p = t;
            if (v2_dist(&p, pos) < r + 6.0f)
                mark(cell_index(cx + dx.v[i], cy + dy.v[i]), bits, on);
        }
    } else {
        s32 n = (s32)((r + r + 0.0f) / 24.0f) + 1;
        s32 lo = -(n / 2);
        s32 hi = n + lo - 1;
        s32 x, y;

        /* sem codigo: so soma usos de hi, para ele ter prioridade sobre x e y na alocacao (a2) */
        asm("" : "=r"(hi) : "0"(hi), "r"(hi), "r"(hi), "r"(hi), "r"(hi));
        for (x = cx + lo; x <= cx + hi; x++) {
            for (y = cy + lo; y <= cy + hi; y++) {
                if (x >= 0 && x < D_003F7368->w && y >= 0 && y < D_003F7368->h)
                    mark(cell_index(x, y), bits, on);
            }
        }
    }
}
