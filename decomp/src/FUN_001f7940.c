#include "../include/common.h"

/* Cria o objeto unico (0xD0 bytes) se D_003F75AC ainda for zero (hipotese). */
extern s32 D_003F75AC;
extern void *FUN_0017b380(s32 size);
extern void FUN_001f72c0(void *mem, s32 a, s32 b, f32 f, s32 c, s32 d, s32 e, s32 g, s32 h, s32 i);

void FUN_001f7940(s32 a, s32 b, f32 f, s32 c, s32 d, s32 e, s32 g, s32 h, s32 i)
{
    if (D_003F75AC == 0)
        FUN_001f72c0(FUN_0017b380(0xD0), a, b, f, c, d, e, g, h, i);
}
