#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

asm(".extern D_003F786C, 4");

extern char D_003F7D52;
extern int D_003F786C;
extern int D_003F6ECC;
extern char D_003F798C;

int game_is_paused(void)
{
    if (D_003F7D52 != 0)
    {
        return D_003F786C;
    }

    return (D_003F786C != 0) ||
           (D_003F6ECC != 0) ||
           (D_003F798C != 0);
}
