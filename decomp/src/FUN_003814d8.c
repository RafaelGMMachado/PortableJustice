typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

s32 FUN_00345c10(s32 *, s32 *, s32 *);
s32 FUN_0039ed10();

extern s32 D_003CA4E8;
extern s32 D_006E9CF8;
extern s32 D_006E9D08;

s32 *FUN_003814d8(void)
{
    s32 *new_var2;
    s32 *new_var;

    new_var2 = &D_006E9CF8;

    if (D_006E9CF8 == 0)
    {
        FUN_0039ed10();

        new_var = &D_003CA4E8;

        FUN_00345c10(
            new_var2,
            new_var,
            &D_006E9D08
        );
    }

    return new_var2;
}
