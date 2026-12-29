/* Indexa uma tabela de textos (nome em char + valor em UTF-16) por espalhamento com sondagem linear. */
#include "../include/function_names.h"
typedef int s32;
typedef short s16;
typedef signed char s8;

extern s32 lib_strlen(const s8 *s);                /* strlen */
extern s32 FUN_001ae850(const s8 *s, s32 n);         /* hash, 13 bits */
extern const s8 *D_0069E3F0[0x2000];

void FUN_001ae898(s8 *s)
{
    while (*s != 0) {
        s32 len = lib_strlen(s);
        s32 h = FUN_001ae850(s, len);
        s16 *w;

        if (s != D_0069E3F0[h]) {
            do {
                h = (h + 1) & 0x1FFF;
            } while (s != D_0069E3F0[h]);
        }
        D_0069E3F0[h] = 0;
        s += len + 1;
        s = (s8 *)(((__PTRDIFF_TYPE__)s + 1) & -2);
        w = (s16 *)s;
        while (*w != 0)
            w++;
        w++;
        s = (s8 *)w;
    }
}
