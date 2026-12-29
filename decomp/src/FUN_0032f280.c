/* FUN_0032f280: detecta sequencias de botoes (um contador por controle) e atualiza os
 * itens da lista com o tempo do quadro. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pad {
    s32 pad0;
    s32 active;  /* 0x04 */
    s32 pad8;
    s32 state;   /* 0x0C */
    s32 pressed; /* 0x10 */
} Pad;

typedef struct Unit {
    char pad0[0x6C];
    char *actor; /* 0x6C */
    char pad70[0x48];
} Unit;

typedef struct Item {
    s32 pad0[2];
    void *anim; /* 0x08 */
} Item;

typedef struct Node {
    Item *item;         /* 0x00 */
    char pad4[0x44];
    struct Node *next;  /* 0x48 */
} Node;

typedef struct List {
    Node *head;
} List;

asm(".extern D_003FA818, 16");
asm(".extern D_003FABF0, 16");
asm(".extern D_003FA1F0, 2");
asm(".extern D_003FA0FC, 4");
asm(".extern D_003FA174, 4");

extern s8 D_003FA818;
extern s32 D_003FABF0;
extern u8 D_003FA1F0[2];
extern s32 D_003FA0FC;
extern s32 D_003FA174;
extern s64 D_003FBFF8;
extern char D_003FA1F8[];
extern Unit D_006C2D60[];

extern s32 FUN_0014feb8(void);
extern Pad *pad_input(s32);
extern signed char player_pad_index(s32);
extern void FUN_001c87a0(s32, s32);
extern void FUN_0014fe28(void *);
#ifdef __mips__ /* no console o valor é lido e passado com 64 bits */
extern s64 FUN_00329278(void);
extern void FUN_00332b38(void *, s64);
#else
extern s32 FUN_00329278(void);
extern void FUN_00332b38(void *, int);
#endif
extern void FUN_0032eab8(Item *);
extern void FUN_003329d0(void *);

void FUN_0032f280(List *self) {
    s32 idle;
    s32 i;
    Node *n;

    if (FUN_0014feb8() != 0) {
        return;
    }
    idle = 1;
    if (D_003FA818 == 3) {
        for (i = 0; i < D_003FABF0; i++) {
            Pad *p = pad_input(i);

            if (p->state & 0x200) {
                s32 b = p->pressed;

                if (b & 0x20) {
                    D_003FA1F0[i] = D_003FA1F0[i] == 0 ? D_003FA1F0[i] + 1 : 0;
                } else if (b & 0x80) {
                    D_003FA1F0[i] = D_003FA1F0[i] == 1 ? D_003FA1F0[i] + 1 : 0;
                } else if (b & 0x40) {
                    D_003FA1F0[i] = D_003FA1F0[i] == 2 ? D_003FA1F0[i] + 1 : 0;
                } else if (b & 0x400) {
                    if (D_003FA1F0[i] == 3) {
                        s32 who;

                        if (D_003FABF0 != 1) {
                            who = player_pad_index(i);
                        } else {
                            who = D_003FA0FC;
                        }
                        *(s16 *)(D_006C2D60[who].actor + 0x3D4) = 0;
                        FUN_001c87a0(who, 2);
                    }
                    D_003FA1F0[i] = 0;
                }
                D_003FBFF8 = 0;
                idle = 0;
            } else {
                D_003FA1F0[i] = 0;
            }
        }
    } else if (D_003FA818 == 0) {
        if (D_003FA174 != -1) {
            Pad *p = pad_input(D_003FA174);

            if (p->state & 0x200) {
                s32 b = p->pressed;

                if (b & 0x20) {
                    D_003FA1F0[0] = D_003FA1F0[0] == 0 ? D_003FA1F0[0] + 1 : 0;
                } else if (b & 0x80) {
                    D_003FA1F0[0] = D_003FA1F0[0] == 1 ? D_003FA1F0[0] + 1 : 0;
                } else if (b & 0x40) {
                    D_003FA1F0[0] = D_003FA1F0[0] == 2 ? D_003FA1F0[0] + 1 : 0;
                } else if (b & 8) {
                    if (D_003FA1F0[0] == 3) {
                        FUN_0014fe28(D_003FA1F8);
                    }
                    D_003FA1F0[0] = 0;
                }
                D_003FBFF8 = 0;
                idle = 0;
            } else {
                D_003FA1F0[0] = 0;
            }
        }
    } else if (D_003FA818 == 2) {
        for (i = 0; i < 2; i++) {
            Pad *p = pad_input(i);

            if (p->active != 0 && (p->state & 4)) {
                D_003FBFF8 = 0;
                idle = 0;
            }
        }
    }
    if (idle) {
        D_003FBFF8 = FUN_00329278();
    }
    for (n = self->head; n != 0; n = n->next) {
        if (n->item->anim != 0) {
            FUN_0032eab8(n->item);
            FUN_00332b38(n->item->anim, D_003FBFF8);
        }
    }
    for (n = self->head; n != 0; n = n->next) {
        if (n->item->anim != 0) {
            FUN_003329d0(n->item->anim);
        }
    }
    D_003FBFF8 = 0;
}
