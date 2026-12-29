typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern void *D_003FA190[2]; /* deduzido */
s32 FUN_0032f128(s32, void *);                        /* extern */
extern s32 D_003FA15C;
extern s32 D_003FA178;
asm(".extern D_003FA190, 8");
asm(".extern D_003FA15C, 4");
asm(".extern D_003FA178, 4");

void FUN_00330430(s32 arg0) {
    FUN_0032f128(D_003FA15C, D_003FA190[arg0]);
    D_003FA178 = arg0;
}
