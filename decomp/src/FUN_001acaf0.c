/* FUN_001acaf0: converte o par de bytes da tabela D_003A5CF4 em (p[0] - 1) * 10 + p[1]; 0 se nao houver. */
#include "../include/common.h"

extern u8 D_003A5CF4[];
extern s32 FUN_001aa6a8(s32 a, s32 b);

s32 FUN_001acaf0(s32 a, s32 b, s32 c)
{
    if (FUN_001aa6a8(a, b) > 0) {
        u8 *r = D_003A5CF4 + a * 0x78;
        u8 *p;

        r += b * 11;
        p = r + (c * 2 + 1);
        if (p[0] >= 2 && p[1]) {
            return (p[0] - 1) * 10 + p[1];
        }
    }
    return 0;
}
