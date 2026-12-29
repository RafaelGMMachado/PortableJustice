#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void Zappo_type(void);
s32 __si_type_info_construct(void *, char *, char *);

extern char D_003EA848[];
extern char D_006EC930[];
extern char D_006EC450[];

void *boss_WMLeaderFusionGenerator_type(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EC930;

    if (*(int *)D_006EC930 == 0)
    {
        Zappo_type();

        new_var = D_003EA848;

        __si_type_info_construct(
            new_var2,
            new_var,
            D_006EC450
        );
    }

    return new_var2;
}
