typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

s32 FUN_00108750(s32 kind, s16 mask) {
    s32 lo = 0;
    s32 hi = -1;

    switch (kind) {
    case 0:
        lo = 1;
        hi = 0x80;
        break;
    case 1:
        lo = 0x800;
        hi = 0x2000;
        break;
    case 2:
        lo = 0x100;
        hi = 0x400;
        break;
    case 3:
        lo = 1;
        hi = 0x8000;
        break;
    }
    while (lo <= hi) {
        if (!(mask & lo))
            return lo;
        lo *= 2;
    }
    return 0;
}
