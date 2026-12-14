/* Leitor de bits (cache de 8 bits). Nomes são hipóteses. */
#include "../include/common.h"

typedef struct BitStream {
    u8 pad00[0x2C];
    u8 *data;      /* 0x2C */
    s64 pos;       /* 0x30 */
    u8 pad38[0x18];
    s64 left;      /* 0x50 */
    s64 cache;     /* 0x58 */
} BitStream;

u64 FUN_0032af18(BitStream *s, s64 n)
{
    u64 result = 0;
    s64 rest;
    s64 need = n;
    s64 p;
    u8 c;

    /* a ordem dos comandos do laço importa para o casamento */
    while (1) {
        rest = need - s->left;
        if (rest > 0) {
            p = s->pos;
            c = s->data[(s32)p];
            result |= s->cache << (s32)rest;
            s->cache = c;
            need = rest;
            s->pos = p + 1;
            s->left = 8;
        } else {
            break; /* com `if (rest <= 0) break;` antes, o laço sai diferente */
        }
    }
    s->left -= need;
    result |= (u64)s->cache >> -(s32)rest;
    s->cache &= 0xFF >> (s32)(8 - s->left);
    return result;
}
