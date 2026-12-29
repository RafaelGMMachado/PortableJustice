#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void Power_Buff_type(void);
s32 __si_type_info_construct(void *, char *, char *);

extern char D_003D9BF8[];
extern char D_006EB3A0[];
extern char D_006EB390[];

void *Power_BuffSpeedBurst_type(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EB3A0;

    if (*(int *)D_006EB3A0 == 0)
    {
        Power_Buff_type();

        new_var = D_003D9BF8;

        __si_type_info_construct(
            new_var2,
            new_var,
            D_006EB390
        );
    }

    return new_var2;
}
