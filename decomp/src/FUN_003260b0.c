/* amx_GetString (Small/Pawn, amx.c): copia uma string do script (empacotada ou nao) para dest. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

s32 amx_GetString(char *dest, s32 *source, s32 use_wchar)
{
    s32 len = 0;

    if (*source > 0xFFFFFF) {
        /* string empacotada: quatro caracteres por celula */
        s32 c = 0;
        s32 i;
        for (i = 3; ; i = (i + 3) % 4u) {
            if (i == 3)
                c = *source++;
            if (use_wchar)
                ((s32 *)dest)[len++] = (char)(c >> i * 8);
            else
                dest[len++] = (char)(c >> i * 8);
            if (dest[len - 1] == '\0')
                break;
        }
    } else {
        if (use_wchar) {
            for (len = 0; *source != 0; len++)
                ((s32 *)dest)[len] = *source++;
        } else {
            while (*source != 0)
                dest[len++] = (char)*source++;
        }
    }
    dest[len] = '\0';
    return 0;
}
