typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_002cb640(void *, void *, f32);  /* extern */
asm(".extern D_003F9B84, 4");
extern s32 D_003F9B84;

void FUN_002e7a30(void *arg0) {
    s32 temp_v1;

    FUN_002cb640(arg0, (char *)arg0 + 0x4F8, 60.0f);
    temp_v1 = (*(s32 *)((char *)arg0 + 0x4AC));
    (*(s32 *)((char *)arg0 + 0x4AC)) = 1;
    (*(s32 *)((char *)arg0 + 0x4B0)) = temp_v1;
    (*(s32 *)((char *)arg0 + 0x4BC)) = 0;
    D_003F9B84 = 0;
}
