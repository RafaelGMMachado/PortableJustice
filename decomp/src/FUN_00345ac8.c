typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern s32 D_003AA684;

s32 FUN_00345ac8(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_003AA684;
    D_003AA684 = arg0;
    return temp_v0;
}
