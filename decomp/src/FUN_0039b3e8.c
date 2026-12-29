#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void GameObject_type(void);
s32 __si_type_info_construct(void *, char *, char *);

extern char D_003E93A8[];
extern char D_006EC790[];
extern char D_006E9C88[];

void *boss_TheKeyGrenade_type(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EC790;

    if (*(int *)D_006EC790 == 0)
    {
        GameObject_type();

        new_var = D_003E93A8;

        __si_type_info_construct(
            new_var2,
            new_var,
            D_006E9C88
        );
    }

    return new_var2;
}
