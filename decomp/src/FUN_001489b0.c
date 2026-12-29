/* FUN_001489b0: sprintf de texto u16 (%% %d %c %s %u %f) com ate 8 argumentos f32.
 * Nomes sao hipoteses. %s e %u leem o texto a partir do proprio slot do argumento. */
#include "../include/function_names.h"
#include "../include/common.h"

extern int lib_sprintf(char *dst, const char *fmt, ...);
extern f64 lib_fptodp(f32 value); /* float -> double */
extern char D_003F7348[];
extern char D_003F7350[];
extern char D_003F7358[];

void FUN_001489b0(u16 *dst, const u16 *fmt, f32 a0, f32 a1, f32 a2, f32 a3, f32 a4, f32 a5, f32 a6, f32 a7) {
    f32 args[8];
    s8 buf[0x50];
    u8 str[0x100];
    s32 n = 0;

    args[0] = a0;
    args[1] = a1;
    args[2] = a2;
    args[3] = a3;
    args[4] = a4;
    args[5] = a5;
    args[6] = a6;
    args[7] = a7;

    for (;;) {
        while (*fmt != '%') {
            if (*fmt == 0) {
                *dst = 0;
                return;
            }
            *dst++ = *fmt++;
        }
        if (fmt[1] == '%') {
            *dst++ = fmt[1];
        }
        if (fmt[1] == 'd') {
            s8 *p;

            lib_sprintf((char *)buf, D_003F7348, (s32)args[n++]);
            for (p = buf; *p != 0; p++) {
                *dst++ = *p;
            }
        }
        if (fmt[1] == 'c') {
            *dst++ = (s32)args[n++];
        }
        if (fmt[1] == 's') {
            u8 *p;

            lib_sprintf((char *)str, D_003F7350, &args[n++]);
            for (p = str; *p != 0; p++) {
                *dst++ = *p;
            }
        }
        if (fmt[1] == 'u') {
            u16 *p;

            for (p = (u16 *)&args[n++]; *p != 0; p++) {
                *dst++ = *p;
            }
        }
        if (fmt[1] == 'f') {
            s8 *p;

            lib_sprintf((char *)buf, D_003F7358, lib_fptodp(args[n++]));
            for (p = buf; *p != 0; p++) {
                *dst++ = *p;
            }
        }
        fmt += 2;
    }
}
