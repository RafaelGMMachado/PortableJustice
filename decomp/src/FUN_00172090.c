/* FUN_00172090: junta os objetos do tipo atual que tocam um ponto, varrendo as células vizinhas da grade 90x90 */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Node {
    struct Node *next;
    s32 pad4;
    s8 type;
    u8 pad9[0x13];
    f32 r;
    u8 pad20[0x10];
    V3 pos;
} Node;

extern Node *D_005760F8[][90];
extern s32 D_003F7B04;
asm(".extern D_003F7B04, 4");

void FUN_00172090(V3 *pos, Node **out, s32 max)
{
    V3 p;
    V3 *pp;
    s32 ylo, yhi, xlo, xhi;
    s32 x, y, count;
    Node *n;

    p = *pos;
    pp = &p;
    count = 0;
    ylo = ((s32)p.y + 0x2BD4) >> 8;
    yhi = ((s32)p.y + 0x2E2C) >> 8;
    xlo = ((s32)p.x + 0x2BD4) >> 8;
    xhi = ((s32)p.x + 0x2E2C) >> 8;
    if (ylo < 0)
        ylo = 0;
    if (xlo < 0)
        xlo = 0;
    if (xhi >= 90)
        xhi = 89;
    if (yhi >= 90)
        yhi = 89;
    for (y = ylo; y <= yhi; y++) {
        for (x = xlo; x <= xhi; x++) {
            for (n = D_005760F8[y][x]; n; n = n->next) {
                if (!(n->pos.x + n->r < pp->x || pp->x < n->pos.x - n->r)
                    && !(n->pos.y + n->r < pp->y || pp->y < n->pos.y - n->r)
                    && !(n->pos.z + n->r < pp->z || pp->z < n->pos.z - n->r)
                    && count < max - 1 && n->type == D_003F7B04)
                    out[count++] = n;
            }
        }
    }
    out[count] = 0;
}
