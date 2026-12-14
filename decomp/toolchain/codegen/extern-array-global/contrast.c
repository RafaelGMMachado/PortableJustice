typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_003887f0();
s32 FUN_00345c10(s32 *, s32 *, s32 *);

extern s32 D_003E3688;
extern s32 D_006EBE50;
extern s32 D_006E9C88;

s32 *FUN_003949c0(void)
{
    s32 *new_var2;
    s32 *new_var;

    new_var2 = &D_006EBE50;

    if (D_006EBE50 == 0)
    {
        FUN_003887f0();

        new_var = &D_003E3688;

        FUN_00345c10(
            new_var2,
            new_var,
            &D_006E9C88
        );
    }

    return new_var2;
}
