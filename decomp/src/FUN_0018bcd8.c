#include "../include/common.h"

typedef struct Block { struct Block *next; } Block;
typedef struct Pool { Block *free; } Pool;

typedef struct Particle {
    s16 x, y, z;    /* 0x00 */
    s16 time;       /* 0x06 */
    u16 vx, vy, vz; /* 0x08 */
    u16 kind;       /* 0x0E */
} Particle;

typedef struct Emitter {
    s32 group;      /* 0x00 */
    s32 slot;       /* 0x04 */
    s32 count;      /* 0x08 */
    s32 layer;      /* 0x0C */
    s32 cost;       /* 0x10 */
    void (*kill)(Particle *);   /* 0x14 */
} Emitter;

typedef struct Kind {
    char pad[0x18];
    Emitter *em;    /* 0x18 */
    char pad1C[0x24];
} Kind;             /* 0x40 */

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
extern s32 D_003A59E0[4];
extern Kind D_00656C80[];
extern s32 D_00656C00[];
extern Pool D_003FAFA4;
extern s16 D_003FAFA8;

s32 FUN_0018bcd8(Slot *s)
{
    s32 i, j, k;
    s32 alive = 0;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 4; k++) {
                Group *g = &s->g[i][j][k];

                if (g->head != 0) {
                    Block *b = g->head;
                    Particle *blk = D_00616C00[b - D_00616AF8];
                    Block *tail = g->tail;
                    s32 n = g->first;
                    s32 used = g->used;
                    s32 life = D_003A59E0[k];

                    while (b != tail || n != used) {
                        Particle *p = &blk[n];
                        Emitter *em = D_00656C80[(s16)p->kind >> 2].em;

                        alive++;
                        if (j == em->layer && !(p->time + life < D_003FAFA8)) {
                            break;
                        }
                        alive--;
                        if (em->kill != 0) {
                            em->kill(p);
                        }
                        p->kind = 0;
                        if (--em->count == 0) {
                            D_00656C00[em->slot] = -1;
                            em->slot = -1;
                        }
                        n++;
                        if ((n & 0x1F) == 0x1F) {
                            if (n == 0xFF && b != tail) {
                                Block *old = b;

                                b = b->next;
                                n = 1;
                                old->next = D_003FAFA4.free;
                                D_003FAFA4.free = old;
                                blk = D_00616C00[b - D_00616AF8];
                            } else {
                                n += 2;
                            }
                        }
                    }
                    g->head = b;
                    g->first = n;
                    if (b == g->tail && n == g->used) {
                        g->first = 1;
                        g->used = 0x101;
                        b->next = D_003FAFA4.free;
                        D_003FAFA4.free = g->head;
                        g->head = 0;
                        g->tail = 0;
                    }
                }
            }
        }
    }
    return alive;
}
