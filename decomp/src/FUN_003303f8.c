typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern char D_003FA180[]; /* deduzido */
extern char D_003FA188[]; /* deduzido */
s32 FUN_0032f128(s32, s8 *);                          /* extern */
extern s32 D_003FA15C;
asm(".extern D_003FA15C, 4");

void FUN_003303f8(void) {
    FUN_0032f128(D_003FA15C, D_003FA180);
    FUN_0032f128(D_003FA15C, D_003FA188);
}
