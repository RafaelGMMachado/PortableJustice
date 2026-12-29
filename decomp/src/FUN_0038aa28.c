typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0038a888(s32, s32, s32);                             /* extern */
s32 FUN_0038a9c0(s32, s32, s32, s32);                     /* extern */

void FUN_0038aa28(s32 arg0, s32 arg1) {
    s32 temp_s0;

    if (((s32) ((arg1 - arg0) * 0xAAAAAAAB) >> 2) >= 0x11) {
        temp_s0 = arg0 + 0xC0;
        FUN_0038a888(arg0, temp_s0, 0);
        FUN_0038a9c0(temp_s0, arg1, 0, 0);
        return;
    }
    FUN_0038a888(arg0, arg1, 0);
}
