#include "../include/common.h"

typedef struct Block { struct Block *next; } Block;
typedef struct Pool { Block *free; } Pool;

typedef struct Group {
    Block *head;    /* 0x00 */
    Block *tail;    /* 0x04 */
    s32 first;      /* 0x08 */
    s32 used;       /* 0x0C */
} Group;

typedef struct Slot {
    Group g[16][4][4];  /* 0x000 */
    char xf[0x30];      /* 0x1000 */
    s32 id;             /* 0x1030 */
    s32 age;            /* 0x1034 */
} Slot;

extern Slot D_005F4558[16];
extern Pool D_003FAFA4;

void FUN_0018ae58(s32 id)
{
    Slot *s;
    s32 i, j, k;
    s32 l, m, n;

    if (id != 0 && D_005F4558[id & 0xFF].id == id) {
        s = &D_005F4558[id & 0xFF];
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 4; k++) {
                    Group *g = &s->g[i][j][k];

                    if (g->head != 0) {
                        Block *b = g->head;
                        Block *tail = g->tail;
                        Block *cur;

                        do {
                            cur = b;
                            b = b->next;
                            cur->next = D_003FAFA4.free;
                            D_003FAFA4.free = cur;
                        } while (cur != tail);
                    }
                }
            }
        }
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
        s->id = 0;
    }
}
