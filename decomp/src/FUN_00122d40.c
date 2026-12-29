typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern void FUN_00122e00(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 FUN_00276e50(s32, s32, s32);

void FUN_00122d40(s32 arg0, s32 arg1, s32 arg2) {
    s32 a;
    s32 b;
    s32 i = 0;
    s32 s3 = 2;
    s32 s2 = 1;

    while (i < 4) {
        a = FUN_00276e50(arg0, s2, arg2);
        if (a < 0)
            break;
        b = FUN_00276e50(arg0, s3, arg2);
        if (b < 0)
            break;
        FUN_00122e00(arg0, arg1, a, b);
        s3 += 2;
        s2 += 2;
        i++;
    }
}
