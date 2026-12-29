/* Converte uma string ASCII para Shift-JIS de largura inteira, em big-endian. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

extern s32 lib_strlen(const u8 *);
extern u16 FUN_0019e250(u8);

void text_to_sjis(const u8 *src, u16 *dst)
{
    s32 i;
    s32 n = lib_strlen(src);

    for (i = 0; i < n; i++) {
        u16 w = FUN_0019e250(src[i]);

        dst[i] = ((u8)w << 8) | (u8)(w >> 8);
    }
    dst[i] = 0;
}
