/* Acrescenta uma entrada vazia à lista do índice dado (até 8). */
#include "../include/common.h"

typedef struct {
    u8 active;      /* 0x00 */
    char p1[0x13];
    s32 a, b, c, d; /* 0x14 */
    char p24[0xC];
    s32 state;      /* 0x30 */
} Entry;

typedef struct {
    char head[0x44];
    Entry e[8];     /* 0x044 */
    s32 count;      /* 0x1E4 */
} Slot;

extern Slot D_0069ACD0[];

void FUN_001a15f8(s32 i)
{
    if (D_0069ACD0[i].count < 8) {
        s32 n = D_0069ACD0[i].count;

        D_0069ACD0[i].e[n].active = 0;
        D_0069ACD0[i].e[n].state = 2;
        D_0069ACD0[i].e[n].a = 0;
        D_0069ACD0[i].e[n].c = 0;
        D_0069ACD0[i].e[n].d = 0;
        D_0069ACD0[i].e[n].b = 0;
        D_0069ACD0[i].count++;
    }
}
