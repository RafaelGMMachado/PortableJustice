typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_002cac98(void *a0);
void FUN_002cb4d0(void *a0);
s32 FUN_002cae10(void *, s32 *);                        /* extern */
extern s32 D_003E78D0;

void FUN_002dad58(void *arg0) {
    (*(s32 *)((char *)arg0 + 0x490)) = 0;
    (*(s32 *)((char *)arg0 + 0x488)) = 6;
    FUN_002cac98(arg0);
    FUN_002cb4d0(arg0);
    FUN_002cae10(arg0, &D_003E78D0);
}
