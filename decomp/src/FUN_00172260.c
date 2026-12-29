/* FUN_00172260: junta os objetos do tipo atual que tocam uma caixa, varrendo as células vizinhas da grade 90x90 */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Box { V3 lo, hi; } Box;
typedef struct Node {
    struct Node *next;
    s32 pad4;
    s8 type;
    u8 pad9[0x13];
    f32 r;
    u8 pad20[4];
    f32 r2;
    u8 pad28[8];
    V3 pos;
} Node;

extern Node *D_005760F8[][90];
extern s32 D_003F7B04;
asm(".extern D_003F7B04, 4");

void FUN_00172260(BYREF_PARAM(Box, box), Node **out, s32 max)
{ BYREF_LOCAL(Box, box)
    Box *pp = &box;
    s32 ylo, yhi, xlo, xhi;
    s32 x, y, count;
    Node *n, *p;

    count = 0;
    ylo = ((s32)box.lo.y + 0x2BD4) >> 8;
    yhi = ((s32)box.hi.y + 0x2E2C) >> 8;
    xlo = ((s32)box.lo.x + 0x2BD4) >> 8;
    xhi = ((s32)box.hi.x + 0x2E2C) >> 8;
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
                p = n;
                if (p && p->r2 != 0.0f
                    && !(n->pos.x + n->r2 < pp->lo.x || pp->hi.x < n->pos.x - n->r2)
                    && !(n->pos.y + n->r2 < pp->lo.y || pp->hi.y < n->pos.y - n->r2)
                    && !(n->pos.z + n->r2 < pp->lo.z || pp->hi.z < n->pos.z - n->r2)
                    && count < max - 1 && n->type == D_003F7B04)
                    out[count++] = n;
            }
        }
    }
    out[count] = 0;
}
