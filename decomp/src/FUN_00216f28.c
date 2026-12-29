/* FUN_00216f28 (SpellPowerKick): instante do proximo golpe na animacao; o contador global roda de 0 a 5.
   Nomes sao hipoteses. */
#include "../include/common.h"

asm(".extern D_003F8C18, 4");

extern s32 D_003F8C18;

f32 FUN_00216f28(s32 alt)
{
    f32 t = 0.0f;

    switch (D_003F8C18) {
    case 0:
        t = 0.05f;
        if (alt)
            t = 0.083333336f;
        break;
    case 1:
        t = 0.21666667f;
        if (alt)
            t = 0.25f;
        break;
    case 2:
        t = 0.38333333f;
        if (alt)
            t = 0.43333334f;
        break;
    case 3:
        t = 0.55f;
        if (alt)
            t = 0.5833333f;
        break;
    case 4:
        t = 0.73333335f;
        if (alt)
            t = 0.76666665f;
        break;
    case 5:
        t = 0.8666667f;
        if (alt)
            t = 0.9166667f;
        break;
    }
    if (++D_003F8C18 >= 6)
        D_003F8C18 = 0;
    return t;
}
