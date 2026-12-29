#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void PhProp_type(void);
s32 __array_type_info_construct(void *, char *, char *);

extern char D_003C9768[];
extern char D_006E9C98[];
extern char D_006E9CB8[];

void *FUN_00380e10(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006E9C98;

    if (*(int *)D_006E9C98 == 0)
    {
        PhProp_type();

        new_var = D_003C9768;

        __array_type_info_construct(
            new_var2,
            new_var,
            D_006E9CB8
        );
    }

    return new_var2;
}
