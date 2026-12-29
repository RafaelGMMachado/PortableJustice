/* amx_SetString (Small/Pawn, amx.c da CompuPhase). */
#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

extern u32 lib_strlen(const char *s);              /* strlen */
extern u32 lib_wcslen(const s32 *s);               /* wcslen */
extern void *lib_memcpy(void *d, const void *s, u32 n); /* memcpy */
extern void FUN_00322b00(u32 *cell);                 /* troca os bytes da célula */

s32 FUN_00325f38(s32 *dest, char *source, s32 pack, s32 use_wchar)
{
    s32 len;
    s32 i;

    len = use_wchar ? lib_wcslen((s32 *)source) : lib_strlen(source);
    if (pack) {
        dest[len / sizeof(s32)] = 0;
        if (use_wchar) {
            for (i = 0; i < len; i++)
                ((char *)dest)[i] = (char)(((s32 *)source)[i]);
        } else {
            lib_memcpy(dest, source, len);
        }
        len /= sizeof(s32);
        while (len >= 0)
            FUN_00322b00((u32 *)&dest[len--]);
    } else {
        if (use_wchar) {
            for (i = 0; i < len; i++)
                dest[i] = (s32)(((s32 *)source)[i]);
        } else {
            for (i = 0; i < len; i++)
                dest[i] = (s32)source[i];
        }
        dest[len] = 0;
    }
    return 0;
}
