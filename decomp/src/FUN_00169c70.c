#include "../include/function_names.h"
asm(".extern D_003F78C0, 4");
extern int D_003F78C0;
extern int screen_width(void);
extern int FUN_0031c488(void);
extern void rect_draw(int a, int b, int c, int d, int e, int rgba);

int FUN_00169c70(int delta)
{
    int s0;
    int t = D_003F78C0 + delta;
    D_003F78C0 = t;
    if (t < 0)
        D_003F78C0 = 0;
    else if (t >= 0x81)
        D_003F78C0 = 0x80;
    if (D_003F78C0 != 0) {
        s0 = screen_width();
        rect_draw(0, 0, s0, FUN_0031c488(), 7, D_003F78C0 << 24);
    }
    return D_003F78C0;
}
