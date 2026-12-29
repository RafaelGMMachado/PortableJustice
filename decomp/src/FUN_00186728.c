typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V2 { f32 x, y; } V2;
s32 FUN_00185af8(s32, s32, V2 *);
s32 FUN_001862d0(s32, s32, V2 *, s32, s32);

s32 FUN_00186728(s32 arg0, s32 arg1, s32 arg2) {
    V2 a;
    V2 b;

    a.x = 0.0f;
    a.y = 0.0f;
    if (FUN_00185af8(arg1, arg0, &a) == 0) {
        return 0;
    }
    b.x = -a.x;
    b.y = -a.y;
    return FUN_001862d0(arg0, arg1, &b, arg2, 0);
}
