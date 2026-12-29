/* Nativa AMX: converte uma string em float. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

extern void amx_GetAddr(void *amx, s32 addr, s32 **phys);
extern void FUN_00325e48(s32 *str, s32 *len);
extern void amx_GetString(char *dst, s32 *src, s32 n);
extern f64 lib_atof(const char *s);
extern f32 lib_dptofp(f64 value);

s32 script_floatstr(void *amx, s32 *params)
{
    char text[64];
    s32 *str;
    s32 len;
    union { f32 v; s32 i; } r;

    amx_GetAddr(amx, params[1], &str);
    FUN_00325e48(str, &len);
    if ((u32)(len - 1) < 59) {
        amx_GetString(text, str, 0);
        r.v = lib_dptofp(lib_atof(text));
    } else {
        r.i = 0;
    }
    return r.i;
}
