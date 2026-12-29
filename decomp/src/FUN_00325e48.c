/* amx_StrLen (Small/Pawn, amx.c): texto compactado (little-endian) ou um caractere por celula. */
#include "../include/function_names.h"
typedef int s32;
typedef unsigned int u32;
typedef int s64 __attribute__((mode(DI)));

extern u32 lib_strlen(const char *s);      /* strlen */

s32 FUN_00325e48(s32 *cstr, s32 *length)
{
    s32 len;

    if (cstr == 0) {
        *length = 0;
        return 25;
    }
    if (*cstr > 0xFFFFFF) {
        s32 c;

        len = lib_strlen((char *)cstr);
        c = cstr[(u32)len / 4];
        len = len - (u32)len % 4;
        while (c & ((s64)0xFFFFFFFFu << 24)) {
            len++;
            c <<= 8;
        }
    } else {
        for (len = 0; cstr[len] != 0; len++)
            ;
    }
    *length = len;
    return 0;
}
