typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern s32 D_003FBF4C;
extern s32 D_003FBF50;
extern s32 D_003FBF58;
extern s32 D_1FC0000[];

void FUN_0031c290(void) {
    D_003FBF4C = -1;
    D_003FBF58 = 0;
    if ((u32) (__SIZE_TYPE__)D_1FC0000 <= 0x01FFFFFFU) {
        D_003FBF50 = 0x02000000;
        return;
    }
    D_003FBF50 = 0x07EFFC00;
}
