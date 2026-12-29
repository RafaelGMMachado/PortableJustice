/* FUN_00192f70: expande um no de busca na grade para os 8 vizinhos (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7EBC, 4");

typedef struct {
    char pad0[0xC];
    s16 x;                      /* 0x0C */
    s16 y;                      /* 0x0E */
    s32 cell;                   /* 0x10 */
    char pad14[0x40 - 0x14];
} Node;

typedef struct {
    s32 x;                      /* 0x00 */
    s32 y;                      /* 0x04 */
    char pad8[0xC];
    void *goal;                 /* 0x14 */
    char pad18[4];
    u16 flags;                  /* 0x1C */
    char pad1E[2];
    s32 done;                   /* 0x20 */
} Search;

typedef struct {
    char pad0[0x30];
    s32 width;                  /* 0x30 */
    char pad34[4];
    s32 *mask;                  /* 0x38 */
} Grid;

typedef struct { s32 v[8]; } Dirs;

extern Grid *D_003F7368;
extern s32 D_003F7EBC;
extern s32 D_003FAA60;
extern Dirs D_003D1F98;
extern Dirs D_003D1FB8;

extern void lib_memset(void *, s32, s32);
extern s32 FUN_00192710(Node *, Node *, void *, u16);
extern s32 FUN_00193290(Search *, Node *, Node *, s32);
extern s32 FUN_00193538(Search *);

void FUN_00192f70(Search *self, Node *node)
{
    Node n;
    Node list[8];
    u8 hit[8];
    Dirs dx;
    Dirs dy;
    s32 count = 0;
    s32 i;
    s32 mask;

    lib_memset(hit, 0, 8);
    dx = D_003D1F98;
    dy = D_003D1FB8;
    mask = D_003F7368->mask[node->cell];
    for (i = 0; i < 8; i++) {
        s32 lo, hi, inside;

        n.x = node->x + dx.v[i];
        n.y = node->y + dy.v[i];
        lo = -(D_003F7EBC / 2);
        hi = D_003F7EBC + lo - 1;
        n.cell = n.x + n.y * D_003F7368->width;
        inside = n.x >= self->x + lo && n.x <= self->x + hi && n.y >= self->y + lo && n.y <= self->y + hi;
        if ((D_003FAA60 & 0x400) || !(((mask >> i) ^ 1) & 1) || inside) {
            if (FUN_00192710(node, &n, self->goal, self->flags) || inside) {
                list[i].x = n.x;
                list[i].y = n.y;
                list[i].cell = n.cell;
                count++;
                hit[i] = 1;
            }
        }
    }
    if (count != 0) {
        if (!hit[1]) {
            hit[0] = 0;
            hit[2] = 0;
        }
        if (!hit[3]) {
            hit[2] = 0;
            hit[4] = 0;
        }
        if (!hit[5]) {
            hit[4] = 0;
            hit[6] = 0;
        }
        if (!hit[7]) {
            hit[6] = 0;
            hit[0] = 0;
        }
        for (i = 0; i < 8; i++) {
            if (hit[i]) {
                if (!FUN_00193290(self, node, &list[i], i)) {
                    if (FUN_00193538(self) > 0)
                        self->done = 1;
                    break;
                }
                if (self->done)
                    break;
            }
        }
    }
}
