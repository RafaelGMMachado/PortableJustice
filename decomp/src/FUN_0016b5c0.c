#include "../include/function_names.h"
typedef struct Info { char pad0[0xC]; int fC; int f10; int f14; } Info;
typedef struct Kind { char pad0[0x784]; int f784; } Kind;
typedef struct Player { char pad0[0x6C]; Kind *kind; char pad70[0xB8 - 0x70]; } Player;

extern int D_003F7A9C;
asm(".extern D_003F7A9C, 4");
extern int D_003FAD70[2];
asm(".extern D_003FAD70, 8");
extern int D_003F736C;
extern Player D_006C2D60[];
extern char D_003CF8D8[];
extern char D_003CF900[];
extern Info *player_pad_input(int);
extern void debug_print(int, const char *, ...);

int FUN_0016b5c0(int id, int mask, int force)
{
    Info *info;
    int i;

    if (D_003F7A9C != 0) {
        for (i = 0; i < 2; i++)
            D_003FAD70[i] = 0;
        D_003F7A9C = 0;
    }
    info = player_pad_input(id);
    if ((info->fC & 4) || (info->f14 & 4) || (info->f10 & 4)) {
        debug_print(0x800000, D_003CF8D8, id, D_003F736C);
        D_003FAD70[id] = D_003F736C;
        return 0;
    }
    if (force == 0 && D_006C2D60[id].kind->f784 == 0xC)
        return 0;
    if (info->f10 & mask) {
        debug_print(0x800000, D_003CF900, D_003F736C);
        return 1;
    }
    return 0;
}
