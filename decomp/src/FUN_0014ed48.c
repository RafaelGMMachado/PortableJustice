#include "../include/function_names.h"
extern int D_003F7380;
extern int D_003FAAF4;
extern void *D_003FAAFC;
extern int D_003FAB10;

extern int text_width(void *, const char *, int);
extern void text_draw_ascii(void *, int, const char *, int);

static inline const int *min_ref(const int *a, const int *b)
{
    return *b < *a ? b : a;
}

static inline int min_int(int a, int b)
{
    return *min_ref(&a, &b);
}

int FUN_0014ed48(void *ctx, int y, const char *text, int width, int top, int bottom, int step)
{
    int top_y = y;
    int x = 0;
    const char *start = text;
    const char *p = start;
    int full = 0;
    int count = 0;
    int len;
    const char *q;
    int w;

    D_003FAAF4 = 0;
    for (; *p; p = q) {
        if (D_003F7380 == 0x11) {
            q = p + 1;
            if (!*p)
                q = p;
        } else {
            for (q = p; *q && *q != ' ' && *q != '\n'; q++) {
                if (text_width(D_003FAAFC, p, q - p) >= width) {
                    q--;
                    break;
                }
            }
            if (*q == ' ')
                q++;
        }
        w = text_width(D_003FAAFC, p, q - p);
        if (x + w >= width) {
            len = min_int(D_003FAB10 - count, p - start);

            if (top < y && y < bottom && !full) {
                text_draw_ascii(ctx, y, start, len);
                D_003FAAF4 = count + len;
            }
            count += len;
            start = p;
            y += step;
            if (count >= D_003FAB10)
                full = 1;
            x = 0;
        }
        x += w;
        if (*q == '\n') {
            q++;
            x += 1000000;
        }
    }
    if (start < p) {
        if (top < y && y < bottom && !full) {
            len = min_int(D_003FAB10 - count, p - start);

            text_draw_ascii(ctx, y, start, len);
            D_003FAAF4 = count + len;
        }
        y += step;
    }
    return y - top_y;
}
