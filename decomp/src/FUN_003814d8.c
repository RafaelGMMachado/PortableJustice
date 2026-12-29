#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

s32 __si_type_info_construct(s32 *, s32 *, s32 *);
s32 Cloth_PS2_type();

extern s32 D_003CA4E8;
extern s32 D_006E9CF8;
extern s32 D_006E9D08;

s32 *Cloth_Load_type(void)
{
    s32 *new_var2;
    s32 *new_var;

    new_var2 = &D_006E9CF8;

    if (D_006E9CF8 == 0)
    {
        Cloth_PS2_type();

        new_var = &D_003CA4E8;

        __si_type_info_construct(
            new_var2,
            new_var,
            &D_006E9D08
        );
    }

    return new_var2;
}
