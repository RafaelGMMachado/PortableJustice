/* Comando de script: ajusta a câmera ativa conforme os limites da primeira entrada. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0xC];
    /* 0x0C */ f32 value;
    /* 0x10 */ f32 next;
    char pad14[0x6C - 0x14];
    /* 0x6C */ void *owner;
    char pad70[0xB8 - 0x70];
} Slot;

extern s32 D_003F85FC;
extern s32 D_003F85F8;
extern Slot D_006C2D60[];
extern void FUN_001c87a0(s32 a, s32 b);

s32 script_playGotItemSound(void)
{
    s32 n = D_003F85FC;

    if (n < 0)
        D_003F85FC = 0;
    else if (n >= 2)
        D_003F85FC = 1;
    if (D_003F85F8 >= 2 && D_006C2D60[n].value <= 0.0f)
        n = D_003F85FC != 1;
    FUN_001c87a0(n, 0xB);
    return 0;
}
