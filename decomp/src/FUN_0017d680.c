/* Converte em ponteiros os deslocamentos da tabela de um recurso carregado. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef int s32;

struct FUN_0017d680_Res {
    u8 pad00[0x10];
    s32 magic;       /* 0x10 */
    u8 pad14[0x36];
    s8 frames;       /* 0x4A */
    u8 pad4B[0x19];
    s8 sides;        /* 0x64 */
    u8 pad65[3];
    s32 table[1];    /* 0x68 */
};

extern void debug_print(s32 type, const char *message, ...);
extern const char D_003D1A48[];

s32 FUN_0017d680(const char *name, struct FUN_0017d680_Res *res)
{
    s32 i;
    s32 n;
    s32 f;
    s32 *p;

    if (res->magic != 0x68)
        debug_print(2, D_003D1A48, name);
    f = res->frames; /* lido antes do if, como no original */
    if (res->sides <= 0)
        res->sides = 1;
    n = f + 1;
    p = res->table;
    for (i = 0; i < res->sides * n; i++) {
        /* tabela de ponteiros de 32 bits dentro do recurso: num port 64 bits precisa de outra representação */
        *p += (s32)(__SIZE_TYPE__)res;
        p++;
    }
    return 0;
}
