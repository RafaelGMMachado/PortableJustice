/* FUN_001b8ef0: suaviza a borda das alturas de um bloco de terreno com os quatro vizinhos */
#include "../include/common.h"

typedef struct Grid {
    s16 h[33][40];
    s16 delta[33][32];
} Grid;
typedef struct Res {
    s32 pad0, pad4;
    Grid *grid;
} Res;
typedef struct Obj {
    Res *res;
    u8 pad4[0x38];
} Obj;
typedef struct Set {
    u8 pad0[0x24];
    Obj *objs;
} Set;
typedef struct Desc {
    s16 west, east, north, south;
    Grid *dst;
} Desc;

static inline Obj *obj_at(Set *set, s32 id)
{
    return &set->objs[id];
}

static inline Grid *grid_of(Set *set, s32 id)
{
    Grid *g = 0;
    if (id != -1)
        g = obj_at(set, id)->res->grid;
    return g;
}

static inline void add(f32 *sum, f32 *total, f32 k, f32 h)
{
    *total += k;
    *sum += h * k;
}

void FUN_001b8ef0(Set *set, Desc *d)
{
    Grid *w, *e, *n, *s, *dst;
    s32 x, y;
    f32 sum, total, k;

    w = grid_of(set, d->west);
    e = grid_of(set, d->east);
    n = grid_of(set, d->north);
    s = grid_of(set, d->south);
    dst = d->dst;
    for (y = 0; y < 32; y++) {
        for (x = 0; x < 32; x++) {
            sum = 0.0f;
            total = 0.0f;
            if (x < 10 && w) {
                add(&sum, &total, (10 - x) * 0.1f, w->h[y + 1][31]);
            }
            if (y < 10 && n) {
                add(&sum, &total, (10 - y) * 0.1f, n->h[32][x]);
            }
            if (x >= 22 && e) {
                add(&sum, &total, (x - 21) * 0.1f, e->h[y + 1][0]);
            }
            if (y >= 22 && s) {
                add(&sum, &total, (y - 21) * 0.1f, s->h[1][x]);
            }
            if (total < 1.0f)
                total = 1.0f;
            dst->delta[y + 1][x] = 0;
            dst->h[y + 1][x] = sum / total;
        }
    }
}
