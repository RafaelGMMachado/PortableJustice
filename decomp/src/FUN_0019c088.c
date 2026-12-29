/* Converte `value` em quadros: value x FUN_0031c488() x escala (1/448 ou 1/480, conforme D_003F7F30),
   arredondado para o inteiro mais próximo. A chamada se repete porque o arredondamento é uma macro.
   Nomes são hipóteses. */
#include "../include/common.h"

asm(".extern D_003F7F30, 4");

extern s32 D_003F7F30;
extern s32 FUN_0031c488(void);

#define ROUND(v) ((v) >= 0.0f ? (s32)((v) + 0.5f) : (s32)((v) - 0.5f))

s32 FUN_0019c088(f32 value)
{
    if (D_003F7F30 != 0) {
        f32 scale = 0.002232142957f;
        return ROUND(value * (f32)FUN_0031c488() * scale);
    } else {
        f32 scale = 0.002083333442f;
        return ROUND(value * (f32)FUN_0031c488() * scale);
    }
}
