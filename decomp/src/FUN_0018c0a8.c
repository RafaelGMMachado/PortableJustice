#include "../include/common.h"

typedef struct Block { struct Block *next; } Block;

typedef struct Particle {
    s16 x, y, z;    /* 0x00 */
    u16 time;       /* 0x06 */
    u16 vx, vy, vz; /* 0x08 */
    u16 unkE;       /* 0x0E */
} Particle;

typedef struct Group {
    Block *head;    /* 0x00 */
    Block *tail;    /* 0x04 */
    s32 first;      /* 0x08 */
    s32 used;       /* 0x0C */
} Group;

typedef struct Slot {
    Group g[16][4][4];
} Slot;

extern Block D_00616AF8[];
extern Particle D_00616C00[][256];

void FUN_0018c0a8(Slot *s)
{
    s32 i, j, k;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 4; k++) {
                Group *g = &s->g[i][j][k];

                if (g->head != 0) {
                    Block *b = g->head;
                    Block *tail = g->tail;
                    s32 n = g->first;
                    s32 used = g->used;
                    Particle *blk = D_00616C00[b - D_00616AF8];

                    while (b != tail || n != used) {
                        Particle *q = &blk[n];

                        q->time -= 0x8000;
                        n++;
                        if ((n & 0x1F) == 0x1F) {
                            if (n == 0xFF) {
                                n = 1;
                                if (b == tail) {
                                    break;
                                }
                                b = b->next;
                                blk = D_00616C00[b - D_00616AF8];
                            } else {
                                n += 2;
                            }
                        }
                    }
                }
            }
        }
    }
}
