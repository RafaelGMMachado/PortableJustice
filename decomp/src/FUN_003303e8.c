typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
asm(".extern D_003FA1AC, 4");
asm(".extern D_003FA1B8, 4");
extern s32 D_003FA1AC;
extern s32 D_003FA1B8;

void FUN_003303e8(s32 arg0) {
    D_003FA1B8 = arg0;
    D_003FA1AC = 1;
}
