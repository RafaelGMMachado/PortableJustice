#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7D52, 1");

typedef struct { char pad[0x6C]; s32 f6C; char pad70[0x48]; } Slot;

extern char D_003CDC98[];
extern s32 D_003F85F8;
extern s8 D_003F7D52;
extern Slot D_006C2D60[];
extern s32 D_003F786C;
extern s8 D_003F7E90;
extern s32 D_003FAC4C;

extern void debug_print(s32, const char *, ...);
extern s32 player_is_present(s32);
extern s32 FUN_001ccca8(s32);
extern signed char player_pad_index(s32);
extern void FUN_003300f0(s32, s32);

void FUN_0015f510(s32 arg)
{
    s32 i;

    debug_print(0x40000, D_003CDC98);
    for (i = 0; i < D_003F85F8; i++) {
        if (player_is_present(i) && D_003F7D52 == 0 && D_006C2D60[i].f6C != 0 && FUN_001ccca8(i) == 0) {
            D_003F786C = 1;
            D_003F7E90 = 1;
            FUN_003300f0(player_pad_index(i), arg);
            D_003FAC4C = 1;
            break;
        }
    }
}
