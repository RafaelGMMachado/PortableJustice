/* Destrutor. Nomes são hipóteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

extern void FUN_003316c8(void *self);
extern void FUN_0033f748(void *p, s32 flags);
extern void FUN_0033fdf0(void *p, s32 flags);
extern void FUN_00328548(void *p, s32 flags);
extern void FUN_0017c7e8(void *ptr);

void FUN_00331278(u8 *self, s32 flags)
{
    FUN_003316c8(self);
    FUN_0033f748(self + 0xB8, 2);
    FUN_0033fdf0(self + 0x80, 2);
    FUN_00328548(self, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
