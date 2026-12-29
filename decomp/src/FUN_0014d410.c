/* Largura de um texto em pixels, com kerning entre pares de glifos. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32;

typedef struct Glyph { char pad0[0xC]; s16 adv; s16 kern; } Glyph;
typedef struct Kern { u16 prev; u16 cur; s16 amount; } Kern;
typedef struct Font { char pad0[8]; Glyph *glyphs; Kern *kerns; char pad10[4]; s16 map[256]; } Font;

extern s8 D_003F7374[];

/* Índice antes da base: o original soma `addu v0,t3,t4`; &glyphs[g] soma na ordem contrária. */
#define GLYPH(f, g) ((Glyph *)((g) * sizeof(Glyph) + (__SIZE_TYPE__)(f)->glyphs))

s32 text_width(Font *font, char *str, s32 len)
{
    s32 prev = -1;
    s32 w = 0;

    if (len == 0) return 0;
    while (*str != 0) {
        s16 g = font->map[*(u8 *)str];
        Glyph *gl;

        if (g <= 0) {
            gl = font->glyphs;
        } else {
            gl = GLYPH(font, g);
            if (gl->kern >= 0) {
                s32 k = gl->kern;
                while (font->kerns[k].cur == g) {
                    if (font->kerns[k].prev == prev) {
                        if (D_003F7374[0] != 0)
                            w += font->kerns[k].amount * 16;
                        else
                            w += font->kerns[k].amount * 8;
                        break;
                    }
                    k++;
                }
            }
            gl = GLYPH(font, g);
        }
        w += gl->adv * 16;
        asm volatile("" : : "r"(w)); /* a soma fica antes de `prev = g` */
        prev = g;
        --len;
        str++;
        if (len == 0) break;
    }
    return w >> 4;
}
