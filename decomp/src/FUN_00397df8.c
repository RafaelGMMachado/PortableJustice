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
s32 __si_type_info_construct(void *, char *, char *);

extern char D_003E5188[];
extern char D_006EC2E8[];
extern char D_006E9CB8[];

void *LooseRockChunk_type(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EC2E8;

    if (*(int *)D_006EC2E8 == 0)
    {
        PhProp_type();

        new_var = D_003E5188;

        __si_type_info_construct(
            new_var2,
            new_var,
            D_006E9CB8
        );
    }

    return new_var2;
}
