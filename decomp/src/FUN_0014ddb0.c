/* FUN_0014ddb0: largura (em 1/16 de pixel, devolvida >> 4) de até n caracteres de um texto u16, com kerning */
#include "../include/common.h"

typedef struct Glyph {
    u16 code;       /* 0x0 */
    char p2[10];
    s16 adv;        /* 0xC */
    s16 kern;       /* 0xE: primeiro par de kerning do glifo, ou < 0 */
} Glyph;

typedef struct Pair {
    u16 prev;       /* 0x0 */
    u16 glyph;      /* 0x2 */
    s16 amt;        /* 0x4 */
} Pair;

typedef struct Font {
    s16 count;      /* 0x0 */
    char p2[6];
    Glyph *glyphs;  /* 0x8 */
    Pair *pairs;    /* 0xC */
    char p10[4];
    s16 map[256];   /* 0x14: caractere -> glifo (< 0 = usa map[45], 0x6E) */
} Font;

extern s8 D_003F7374;

static inline u16 find(Font *f, u16 c)
{
    s32 i;
    if (c == 10)
        return 0x7FF;
    if (c < 0x100) {
        s16 *e = f->map;
        e += c;
        if (*e < 0)
            return f->map[45];
        return *e;
    }
    for (i = 0; i < f->count; i++) {
        if (f->glyphs[i].code == c)
            return i;
    }
    return 0;
}
s32 FUN_0014ddb0(Font *f, u16 *str, s32 n)
{
    s32 prev = -1;
    s32 total = 0;
    if (n == 0)
        return 0;
    while (*str != 0) {
        u16 c = *str;
        s32 gi;
        gi = find(f, c);
        if (gi != 0x7FF) {
            if (!(gi > 0)) {
                total += f->glyphs->adv << 4;
            } else {
                s32 k;
                s32 kk = f->glyphs[gi].kern;
                if (kk >= 0) {
                    Pair *p = f->pairs;
                    k = kk;
                    if (p[k].glyph == gi) {
                        do {
                            if (p[k].prev == prev) {
                                if (D_003F7374)
                                    total += p[k].amt << 4;
                                else
                                    total += p[k].amt << 3;
                                break;
                            }
                            k++;
                        } while (p[k].glyph == gi);
                    }
                }
                total += f->glyphs[gi].adv << 4;
            }
            prev = gi;
        }
        n--;
        if (n == 0)
            break;
        str++;
    }
    return total >> 4;
}
