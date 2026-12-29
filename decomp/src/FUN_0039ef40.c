typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32;
extern s32 D_003F9E98;
asm(".extern D_003F9E98, 4");

void FUN_0039ef40(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1) {
    if (D_003F9E98 == 0) {
        asm volatile("lqc2 $vf1,0(%0)" :: "r"(a0));
        asm volatile("lqc2 $vf2,0(%0)" :: "r"(a1));
        asm volatile("lqc2 $vf3,0(%0)" :: "r"(a2));
        asm volatile("lqc2 $vf4,0(%0)" :: "r"(a3));
        asm volatile("lqc2 $vf5,0(%0)" :: "r"(t0));
        asm volatile("lqc2 $vf6,0(%0)" :: "r"(t1));
        return;
    }
        asm volatile("lqc2 $vf7,0(%0)" :: "r"(a0));
        asm volatile("lqc2 $vf8,0(%0)" :: "r"(a1));
        asm volatile("lqc2 $vf9,0(%0)" :: "r"(a2));
        asm volatile("lqc2 $vf10,0(%0)" :: "r"(a3));
        asm volatile("lqc2 $vf11,0(%0)" :: "r"(t0));
        asm volatile("lqc2 $vf12,0(%0)" :: "r"(t1));
}
