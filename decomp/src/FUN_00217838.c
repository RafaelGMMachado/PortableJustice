typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; int (*fn)(); };
s32 FUN_00108860(s32, s32, s32, s32);                 /* extern */
s32 FUN_001a4038(s32);                                /* extern */
s32 FUN_00217360(void *, s32);                          /* extern */
extern s32 D_003F736C;

void FUN_00217838(void *arg0) {
    s32 temp_a2;
    void *temp_v0;

    temp_a2 = (*(s32 *)((char *)arg0 + 0x38));
    if ((temp_a2 != 0) && (FUN_00108860((*(s32 *)((char *)arg0 + 0x10)) + 0xA8, (*(s32 *)((char *)arg0 + 0x40)), temp_a2, 1) == 0)) {
        (*(s32 *)((char *)arg0 + 0x38)) = 0;
        FUN_001a4038((*(s32 *)((char *)arg0 + 0x3C)));
        FUN_00217360(arg0, 1);
    }
    if (D_003F736C >= ((*(s32 *)((char *)arg0 + 0x34)) - 1)) {
        temp_v0 = (void *)(__SIZE_TYPE__)((*(s32 *)((char *)arg0 + 0x2C)));
        ((struct VEnt *)temp_v0)[2].fn((char *)arg0 + ((struct VEnt *)temp_v0)[2].delta);
    }
}