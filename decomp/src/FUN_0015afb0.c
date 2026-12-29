/* Despejo de memoria no log: endereco, 2x8 bytes em hexa e os caracteres imprimiveis. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

extern const char D_003CC140[];
extern const char D_003CC168[];
extern const char D_003CC180[];

extern s32 lib_sprintf(char *out, const char *fmt, ...);
extern void debug_print(s32 level, const char *fmt, ...);

static inline s8 printable(u8 c)
{
    if ((u32)(c - 0x20) < 0x60)
        return c;
    return '.';
}

void FUN_0015afb0(u8 *p, s32 size)
{
    s32 i;

    for (i = 0; i < size; i += 0x11) {
        char hex1[0x20], hex2[0x20], text1[0x20], text2[0x20];

        lib_sprintf(hex1, D_003CC140, p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7]);
        lib_sprintf(hex2, D_003CC140, p[8], p[9], p[10], p[11], p[12], p[13], p[14], p[15]);
        lib_sprintf(text1, D_003CC168, printable(p[0]), printable(p[1]), printable(p[2]), printable(p[3]),
                     printable(p[4]), printable(p[5]), printable(p[6]), printable(p[7]));
        lib_sprintf(text2, D_003CC168, printable(p[8]), printable(p[9]), printable(p[10]), printable(p[11]),
                     printable(p[12]), printable(p[13]), printable(p[14]), printable(p[15]));
        debug_print(2, D_003CC180, p, hex1, hex2, text1, text2);
        p += 0x10;
    }
}
