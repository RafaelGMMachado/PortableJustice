#include "../include/function_names.h"
#include "../include/common.h"

/* Cria o objeto unico (0xD0 bytes) se D_003F75AC ainda for zero (hipotese). */
extern s32 D_003F75AC;
extern void *FUN_0017b380(s32 size);
#ifdef __mips__
extern void Power_Flyer_construct(void *mem, s32 a, s32 b, f32 f, s32 c, s32 d, s32 e, s32 g, s32 h, s32 i);
#else
extern void Power_Flyer_construct(void *mem, s32 a, f32 f, s32 b, s32 c, s32 d, s32 e, s32 g, s32 h, s32 i);
#endif

void FUN_001f7940(s32 a, s32 b, f32 f, s32 c, s32 d, s32 e, s32 g, s32 h, s32 i)
{
    if (D_003F75AC == 0)
#ifdef __mips__
        Power_Flyer_construct(FUN_0017b380(0xD0), a, b, f, c, d, e, g, h, i);
#else
        Power_Flyer_construct(FUN_0017b380(0xD0), a, f, b, c, d, e, g, h, i);
#endif
}
