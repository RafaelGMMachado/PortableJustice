#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void Creature_type(void);
s32 __class_type_info_construct(void *, char *, char *, int);

extern char D_003F7D68[];
extern char D_006EA3B0[];
extern char D_003F7D70[];

void *Player_type(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EA3B0;

    if (*(int *)D_006EA3B0 == 0)
    {
        Creature_type();

        new_var = D_003F7D68;

        __class_type_info_construct(new_var2, new_var, D_003F7D70, 1);
    }

    return new_var2;
}
