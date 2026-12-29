#include "../include/function_names.h"
asm(".extern D_003F7F30, 4");
extern int screen_width(void);
extern int D_003F7F30;

float FUN_0019c1f0(float x)
{
    if (D_003F7F30 != 0)
        return x * screen_width() * 0.0012562814f;
    return x * screen_width() * 0.0015625f;
}
