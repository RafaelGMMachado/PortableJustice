/* Reinicia o sistema de partículas: efeitos ativos, grades e lista de blocos livres. Nomes são hipóteses. */
#include "../include/common.h"

asm(".extern D_003F7E94, 4");

typedef struct Block { struct Block *next; } Block;
typedef struct Pool { Block *free; } Pool;

typedef struct Emitter {
    s32 group;      /* 0x00 */
    s32 slot;       /* 0x04 */
    s32 count;      /* 0x08 */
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
    Group g[16][4][4];  /* 0x000 */
    char xf[0x30];      /* 0x1000 */
    s32 id;             /* 0x1030 */
    s32 age;            /* 0x1034 */
} Slot;

extern s32 D_00656C00[];
extern Kind D_00656C80[];
extern Slot D_005ECC60;
extern Slot D_005F4558[16];
extern Block D_00616AF8[64];
extern Pool D_003FAFA4;
extern s32 D_003F7E94;
extern s32 D_003FAFAC;

extern void FUN_0018e3e8(void);
extern void FUN_0018ac50(void);

static inline void slot_clear(Slot *s)
{
    s32 i, j, k;
    s32 l, m, n;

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
}

void FUN_0018afc0(void)
{
    s32 i, j, k;

    for (i = 1; i < 32; i++) {
        if (D_00656C00[i] != -1) {
            D_00656C80[i].em->count = 0;
            D_00656C80[i].em->slot = -1;
            D_00656C00[i] = -1;
        }
    }
    D_003F7E94 = 0;
    D_003FAFAC = 0;
    slot_clear(&D_005ECC60);
    for (j = 0; j < 16; j++) {
        if (D_005F4558[j].id != 0)
            slot_clear(&D_005F4558[j]);
    }
    D_003FAFA4.free = D_00616AF8;
    for (k = 0; k < 63; k++)
        D_00616AF8[k].next = &D_00616AF8[k + 1];
    D_00616AF8[k].next = 0;
    FUN_0018e3e8();
    FUN_0018ac50();
}
