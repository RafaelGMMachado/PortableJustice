#include "../include/function_names.h"
typedef int s32; typedef unsigned short u16;

extern s32 D_003F7380;
extern s32 D_003FAAF4;
extern s32 D_003FAAFC;
extern s32 D_003FAB10;
extern s32 FUN_0014ddb0(s32 font, const u16 *str, s32 len);
extern void text_draw(s32 x, s32 y, const u16 *str, s32 len);

static inline const s32 *pmin(const s32 *a, const s32 *b)
{
    return *b < *a ? b : a;
}

static inline s32 imin(s32 a, s32 b)
{
    return *pmin(&a, &b);
}

s32 FUN_0014eaa0(s32 x, s32 y, const u16 *text, s32 maxWidth, s32 top, s32 bottom, s32 lineHeight)
{
    const u16 *line = text;
    const u16 *word = line;
    const u16 *p;
    s32 width = 0;
    s32 done = 0;
    s32 count = 0;
    s32 startY = y;
    s32 w;
    s32 n;

    D_003FAAF4 = 0;
    while (*word) {
        if (D_003F7380 == 0x11) {
            p = word;
            if (*word)
                p = word + 1;
        } else {
            p = word;
            while (*p && *p != ' ' && *p != '\n') {
                if (FUN_0014ddb0(D_003FAAFC, word, p - word) >= maxWidth) {
                    if (p == text)
                        return 0;
                    p--;
                    break;
                }
                p++;
            }
            if (*p == ' ')
                p++;
        }
        w = FUN_0014ddb0(D_003FAAFC, word, p - word);
        if (width + w >= maxWidth) {
            n = imin(D_003FAB10 - count, word - line);
            if (top < y && y < bottom && !done) {
                text_draw(x, y, line, n);
                D_003FAAF4 = count + n;
            }
            count += n;
            line = word;
            y += lineHeight;
            if (count >= D_003FAB10)
                done = 1;
            width = 0;
        }
        width += w;
        if (*p == '\n') {
            p++;
            width += 1000000;
        }
        word = p;
    }
    if (line < word) {
        if (top < y && y < bottom && !done) {
            n = imin(D_003FAB10 - count, word - line);
            text_draw(x, y, line, n);
            D_003FAAF4 = count + n;
        }
        y += lineHeight;
    }
    return y - startY;
}
