#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F73D8, 4");

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Quad {
    s16 r, g, b, a;         /* 0x00 */
    s16 x0, y0, z0;         /* 0x08 */
    s16 flag;               /* 0x0E */
    s16 x1, y1, z1;         /* 0x10 */
    s16 tex;                /* 0x16 */
    s16 x2, y2, z2;         /* 0x18 */
    s16 one;                /* 0x1E */
} Quad;

typedef struct Cell {
    Quad q[31];             /* 0x000 */
    char pad3E0[0x10];
    struct Cell *next;      /* 0x3F0 */
    s16 minz, maxz;         /* 0x3F4 */
    s32 count;              /* 0x3F8 */
    s32 total;              /* 0x3FC */
} Cell;

extern Cell *D_00571A50[30][30];
extern Cell *D_003FAAEC;
extern s32 D_003F73D8;
extern s32 FUN_001733d8(V3 *);

/* Acrescenta um triangulo na celula do mapa em `pos` (nomes sao hipoteses). */
Quad *floor_sprite_add(V3 *pos, V3 *a, V3 *b, s32 tex)
{
    s32 x = ((s32)pos->x + 0x1E00) >> 9;
    s32 y = ((s32)pos->y + 0x1E00) >> 9;
    Cell **slot;
    Cell *c;
    s32 n;
    s32 col;
    V3 p;

    if ((u32)x >= 30 || y < 0 || y >= 30)
        return 0;
    slot = (Cell **)(x * sizeof(Cell *) + y * sizeof(D_00571A50[0]) + (__SIZE_TYPE__)D_00571A50);
    c = *slot;
    if (!c) {
        Cell *f = D_003FAAEC;

        if (!f)
            return 0;
        *slot = f;
        c = f;
        D_003FAAEC = c->next;
        c->next = 0;
    }
    n = c->count;
    if (n > 30)
        return 0;
    p = *pos;
    col = FUN_001733d8(&p);
    c->q[n].r = col & 0xFF;
    c->q[n].g = (col >> 8) & 0xFF;
    c->q[n].b = (col >> 16) & 0xFF;
    c->q[n].a = 0x80;
    c->q[n].x0 = pos->x * 4.0f;
    c->q[n].y0 = pos->y * 4.0f;
    c->q[n].z0 = (pos->z + 3.0f) * 4.0f;
    c->q[n].flag = 0;
    c->q[n].x1 = a->x * 4.0f;
    c->q[n].y1 = a->y * 4.0f;
    c->q[n].z1 = a->z * 4.0f;
    c->q[n].x2 = b->x * 4.0f;
    c->q[n].y2 = b->y * 4.0f;
    c->q[n].z2 = b->z * 4.0f;
    c->q[n].tex = tex * 2 + 0x3C5;
    c->q[n].one = 1;
    c->count++;
    c->total += c->q[n].flag;
    if (pos->z < c->minz)
        c->minz = pos->z;
    if (c->maxz < pos->z)
        c->maxz = pos->z;
    D_003F73D8++;
    return &c->q[n];
}
