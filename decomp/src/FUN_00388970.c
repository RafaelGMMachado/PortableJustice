/* Zera a grade 16x4x4 de grupos de blocos (mesma grade da FUN_0018ae58; nomes são hipóteses). */
#include "../include/common.h"


typedef struct Group {
    void *head;     /* 0x00 */
    void *tail;     /* 0x04 */
    s32 first;      /* 0x08 */
    s32 used;       /* 0x0C */
} Group;

typedef struct Slot {
    Group g[16][4][4];
} Slot;

void FUN_00388970(Slot *s)
{
    s32 l, m, n;

    for (l = 0; l < 16; l++) {
        for (m = 0; m < 4; m++) {
            for (n = 0; n < 4; n++) {
                s->g[l][m][n].head = 0;
                s->g[l][m][n].tail = 0;
                s->g[l][m][n].first = 1;
                s->g[l][m][n].used = 0x101;
            }
        }
    }
}
