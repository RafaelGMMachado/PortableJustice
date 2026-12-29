#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void EffectRegenerate_type(void);
s32 __si_type_info_construct(void *, char *, char *);

extern char D_003CB448[];
extern char D_006E9F60[];
extern char D_006E9F50[];

void *EffectPlayerRegenerate_type(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006E9F60;

    if (*(int *)D_006E9F60 == 0)
    {
        EffectRegenerate_type();

        new_var = D_003CB448;

        __si_type_info_construct(
            new_var2,
            new_var,
            D_006E9F50
        );
    }

    return new_var2;
}
