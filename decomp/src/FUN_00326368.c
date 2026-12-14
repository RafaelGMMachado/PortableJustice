/* Nativa AMX: converte uma string em float. Nomes são hipóteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

extern void FUN_00325d18(void *amx, s32 addr, s32 **phys);
extern void FUN_00325e48(s32 *str, s32 *len);
extern void FUN_003260b0(char *dst, s32 *src, s32 n);
extern f64 FUN_00376c80(const char *s);
extern f32 FUN_00345798(f64 value);

s32 FUN_00326368(void *amx, s32 *params)
{
    char text[64];
    s32 *str;
    s32 len;
    union { f32 v; s32 i; } r;

    FUN_00325d18(amx, params[1], &str);
    FUN_00325e48(str, &len);
    if ((u32)(len - 1) < 59) {
        FUN_003260b0(text, str, 0);
        r.v = FUN_00345798(FUN_00376c80(text));
    } else {
        r.i = 0;
    }
    return r.i;
}
