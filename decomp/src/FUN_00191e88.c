#include "../include/common.h"

typedef struct Rec { s32 w[16]; } Rec;

typedef struct Em {
    char pad0[4];
    s32 f4;
    char pad8[0x10];
    Rec rec;
} Em;

extern s32 D_00656C00[];
extern Rec D_00656C80[];

s32 FUN_00191e88(Em *a0) {
    s32 i = 0;

    for (; i < 0x20 && D_00656C00[i] != -1; i++) ;
    if (i == 0x20) return 0;
    D_00656C00[i] = 1;
    a0->f4 = i;
    D_00656C80[i] = a0->rec;
    return 1;
}
