#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

/* Desenha um texto com quebra de linha na largura dada; so desenha linhas entre top e bottom.
   No idioma 0x11 quebra por caractere, nos outros por palavra. Retorna a altura ocupada (hipotese). */
extern s32 D_003F7380;
extern void *D_003FAAFC;
extern s32 text_width(void *font, char *str, s32 len);
extern void text_draw_centered(void *self, s32 y, char *str, s32 len);

s32 FUN_0014f4b0(void *self, s32 y, char *text, s32 width, s32 top, s32 bottom, s32 lineHeight) {
    s32 start;
    s32 used;
    s32 w;
    char *line;
    char *word;
    char *next;

    start = y;
    line = text;
    word = line;
    used = 0;
    while (*word != 0) {
        if (D_003F7380 == 0x11) {
            next = word + 1;
            if (*word == 0) {
                next = word;
            }
        } else {
            next = word;
            while (*next != 0 && *next != ' ' && *next != '\n') {
                next++;
            }
            if (*next == ' ') {
                next++;
            }
        }
        w = text_width(D_003FAAFC, word, next - word);
        if (used + w >= width) {
            if (top < y && y < bottom) {
                text_draw_centered(self, y, line, word - line);
            }
            line = word;
            used = 0;
            y += lineHeight;
        }
        used += w;
        if (*next == '\n') {
            next++;
            used += 1000000;
        }
        word = next;
    }
    if (line < word) {
        if (top < y && y < bottom) {
            text_draw_centered(self, y, line, word - line);
        }
        y += lineHeight;
    }
    return y - start;
}
