typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; int (*fn)(); };
s32 FUN_001a4038(s32);                                /* extern */
s32 FUN_00240bc8(void *);                             /* extern */
extern s32 D_003F736C;

void FUN_00240b48(void *arg0) {
    s32 temp_a0;
    void *temp_v0;

    temp_a0 = (*(s32 *)((char *)arg0 + 0x70));
    if (temp_a0 != -1) {
        FUN_001a4038(temp_a0);
        (*(s32 *)((char *)arg0 + 0x70)) = -1;
    }
    if ((*(s32 *)((char *)arg0 + 0x6C)) == D_003F736C) {
        temp_v0 = (void *)(__SIZE_TYPE__)((*(s32 *)((char *)arg0 + 0x2C)));
        ((struct VEnt *)temp_v0)[2].fn((char *)arg0 + ((struct VEnt *)temp_v0)[2].delta);
        return;
    }
    FUN_00240bc8(arg0);
}
