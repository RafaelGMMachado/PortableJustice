#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void ActionProp_type(void);
s32 __si_type_info_construct(void *, char *, char *);

extern char D_003E3438[];
extern char D_006EBE40[];
extern char D_006EBD60[];

void *BoostProp_type(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EBE40;

    if (*(int *)D_006EBE40 == 0)
    {
        ActionProp_type();

        new_var = D_003E3438;

        __si_type_info_construct(
            new_var2,
            new_var,
            D_006EBD60
        );
    }

    return new_var2;
}
