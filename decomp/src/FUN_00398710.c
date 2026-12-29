#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void Swingable_type(void);
s32 __si_type_info_construct(void *, char *, char *);

extern char D_003E5D60[];
extern char D_006EC3E8[];
extern char D_006EC530[];

void *TorcheLamp_type(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EC3E8;

    if (*(int *)D_006EC3E8 == 0)
    {
        Swingable_type();

        new_var = D_003E5D60;

        __si_type_info_construct(
            new_var2,
            new_var,
            D_006EC530
        );
    }

    return new_var2;
}
