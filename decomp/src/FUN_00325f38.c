/* amx_SetString (Small/Pawn, amx.c da CompuPhase). */
typedef signed char s8;
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

extern u32 FUN_003751d8(const char *s);              /* strlen */
extern u32 FUN_00378f30(const s32 *s);               /* wcslen */
extern void *FUN_00374a44(void *d, const void *s, u32 n); /* memcpy */
extern void FUN_00322b00(u32 *cell);                 /* troca os bytes da célula */

s32 FUN_00325f38(s32 *dest, char *source, s32 pack, s32 use_wchar)
{
    s32 len;
    s32 i;

    len = use_wchar ? FUN_00378f30((s32 *)source) : FUN_003751d8(source);
    if (pack) {
        dest[len / sizeof(s32)] = 0;
        if (use_wchar) {
            for (i = 0; i < len; i++)
                ((char *)dest)[i] = (char)(((s32 *)source)[i]);
        } else {
            FUN_00374a44(dest, source, len);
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
