/* FUN_00167090: escolhe o no do caminho mais proximo da posicao do objeto.
 * Nomes e layout sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Node {
    V3 pos;
    char pad[0x40 - 0xC];
} Node;

typedef struct Path {
    s32 _00;
    s32 count;      /* 0x04 */
    char _08[0xC];
    Node *nodes;    /* 0x14 */
} Path;

typedef struct Walker {
    V3 *pos;        /* 0x00 */
    char _04[0xD];
    u8 ready;       /* 0x11 */
    char _12[0xA];
    s32 path;       /* 0x1C */
    s32 node;       /* 0x20 */
} Walker;

extern Path *D_00575530[];
extern float sqrtf(float);

static inline f32 v3_dist(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

void FUN_00167090(Walker *w)
{
    Path *p = D_00575530[w->path];
    f32 best = v3_dist(w->pos, &p->nodes[0].pos);
    s32 bi = 0;
    s32 i;

    for (i = 1; i < p->count; i++) {
        f32 d = v3_dist(w->pos, &p->nodes[i].pos);
        if (d < best) {
            best = d;
            bi = i;
        }
    }
    w->node = bi;
    w->ready = 1;
}
