#include "../include/common.h"

extern s8 D_003AA3F0[];     /* bits de comprimento -> bytes de continuação - 1 */
extern s64 D_003AA400[];    /* menor código válido por comprimento */

/* Lê um código UTF-8 de `p`; devolve 0, ou 25 se a sequência é inválida. */
s32 func_003261B0(u8 *p, u8 **end, s32 *out)
{
    u8 b;
    s32 c, n;

    if (out)
        *out = 0;
    if (end)
        *end = p;
    b = *p++;
    if ((s8)b >= 0) {
        c = b;
    } else {
        if (b < 0xC0 || b > 0xFD)
            return 25;
        n = D_003AA3F0[(b >> 2) & 0xF];
        c = b & (0x1F >> n);
        switch (n) {
        case 4:
            b = *p++;
            if ((b & 0xC0) != 0x80) goto invalid;
            c = (c << 6) | (b & 0x3F);
        case 3:
            b = *p++;
            if ((b & 0xC0) != 0x80) goto invalid;
            c = (c << 6) | (b & 0x3F);
        case 2:
            b = *p++;
            if ((b & 0xC0) != 0x80) goto invalid;
            c = (c << 6) | (b & 0x3F);
        case 1:
            b = *p++;
            if ((b & 0xC0) != 0x80) goto invalid;
            c = (c << 6) | (b & 0x3F);
        case 0:
            b = *p++;
            if ((b & 0xC0) != 0x80) goto invalid;
            c = (c << 6) | (b & 0x3F);
        }
        if (c < D_003AA400[n]) goto invalid;
        if (c >= 0xD800 && c < 0xE000) goto invalid;
        if (c == 0xFFFE) goto invalid;
        if (c == 0xFFFF) goto invalid;
    }
    if (out)
        *out = c;
    if (end)
        *end = p;
    return 0;
invalid:
    return 25;
}
