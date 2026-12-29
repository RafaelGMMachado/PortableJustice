/* Preenche os cinco poderes de um jogador conforme o heroi. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct { s32 power; s32 level; } Slot;
typedef struct { u8 pad0[0x8C]; Slot slot[5]; u8 padB4[4]; } Player;

extern Player D_006C2D60[];

static inline void set5(Player *p, s32 a, s32 b, s32 c, s32 d, s32 e)
{
    p->slot[0].power = a;
    p->slot[1].power = b;
    p->slot[2].power = c;
    p->slot[3].power = d;
    p->slot[4].power = e;
}

void FUN_001ccea8(s32 player, s32 hero)
{
    Player *p = &D_006C2D60[player];
    s32 i;

    for (i = 0; i < 5; i++)
        p->slot[i].level = 1;
    switch (hero) {
    case 0: set5(p, 5, 7, 6, 4, 11); break;
    case 1: set5(p, 24, 40, 39, 41, 27); break;
    case 2: set5(p, 14, 12, 10, 15, 54); break;
    case 3: set5(p, 28, 26, 17, 25, 9); break;
    case 4: set5(p, 50, 44, 43, 42, 47); break;
    case 5: set5(p, 1, 29, 18, 33, 21); break;
    case 6: set5(p, 45, 48, 49, 51, 46); break;
    case 7: set5(p, 2, 30, 19, 34, 22); break;
    case 8: set5(p, 3, 31, 20, 35, 23); break;
    case 9: set5(p, 55, 56, 58, 59, 57); break;
    case 10: set5(p, 63, 60, 62, 61, 0); break;
    case 11: set5(p, 67, 66, 65, 64, 0); break;
    case 12: set5(p, 69, 68, 70, 71, 0); break;
    case 13: set5(p, 76, 77, 78, 79, 0); break;
    case 14: set5(p, 72, 73, 74, 75, 0); break;
    }
}
