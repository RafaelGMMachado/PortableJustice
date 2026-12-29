typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
int FUN_002cb490(void *);
void FUN_002cb4d0(void *a0);
s32 FUN_002e86e8(void *);
s32 FUN_002cc2f0(void *);                             /* extern */
s32 FUN_002e8df8(void *);                       /* extern */
s32 FUN_002e8fd0(void *);                       /* extern */
extern u32 D_003F7278;

void FUN_002e85f0(void *arg0) {
    u32 temp_v1;
    u32 temp_v1_2;

    if (FUN_002cb490(arg0) != 0) {
        FUN_002cb4d0(arg0);
        FUN_002cc2f0(arg0);
        if ((*(s32 *)((char *)arg0 + 0x4CC)) >= 6) {
            temp_v1 = (D_003F7278 * 0x19660D) + 0x3C6EF35F;
            D_003F7278 = temp_v1;
            if ((s32) ((u32) (temp_v1 >> 0x10) % 100U) < 0x1E) {
                temp_v1_2 = (temp_v1 * 0x19660D) + 0x3C6EF35F;
                D_003F7278 = temp_v1_2;
                if ((s32) ((u32) (temp_v1_2 >> 0x10) % 100U) < 0x32) {
                    FUN_002e8df8(arg0);
                    (*(s32 *)((char *)arg0 + 0x4CC)) = 0;
                    return;
                }
                FUN_002e8fd0(arg0);
                (*(s32 *)((char *)arg0 + 0x4CC)) = 0;
                return;
            }
            FUN_002e86e8(arg0);
            return;
        }
        FUN_002e86e8(arg0);
    }
}
