#include "../include/function_names.h"
extern int D_003FAAFC;
extern int text_width(int, int, int);
extern void FUN_00148600(char *, int);
extern void text_draw(int, int, char *, int);

void text_draw_centered(int x, int y, int str, int c)
{
    char buf[0x800];
    x -= text_width(D_003FAAFC, str, c) >> 1;
    FUN_00148600(buf, str);
    text_draw(x, y, buf, c);
}
