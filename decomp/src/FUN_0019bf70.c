/* Converte `value` em quadros: value x FUN_0031c480() x escala (1/796 ou 1/640, conforme D_003F7F30),
   arredondado para o inteiro mais próximo. A chamada se repete porque o arredondamento é uma macro.
   Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7F30, 4");

extern s32 D_003F7F30;
extern s32 screen_width(void);

#define ROUND(v) ((v) >= 0.0f ? (s32)((v) + 0.5f) : (s32)((v) - 0.5f))

s32 screen_scale_x(f32 value)
{
    if (D_003F7F30 != 0) {
        f32 scale = 0.0012562814f;
        return ROUND(value * (f32)screen_width() * scale);
    } else {
        f32 scale = 0.0015625f;
        return ROUND(value * (f32)screen_width() * scale);
    }
}
