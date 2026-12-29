#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void debug_print(int a0, char *a1, ...);
asm(".extern D_003F7C10, 4");
extern char D_003D0688[];
extern s32 D_003F7C10;
extern u8 D_005B6BD0[];
typedef struct Px { u8 a; u8 b; } Px;

s32 FUN_00177378(u8 *dst) {
    s32 y;
    s32 x;
    s32 off;
    s32 row;

    debug_print(2, D_003D0688);
    y = 0;
    do {
        x = 0;
        off = 4;
        do {
            row = y * 0x1B0;
            *dst = (((Px *)(D_005B6BD0 + x * 2 + row))->b & 0xF0) + (((Px *)(D_005B6BD0 + row + off))->b >> 4);
            x += 4;
            off += 8;
            dst++;
        } while (x < 0xD8);
        y += 2;
    } while (y < 0xD8);
    return D_003F7C10;
}
