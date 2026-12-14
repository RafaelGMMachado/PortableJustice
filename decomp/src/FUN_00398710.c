typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_0039a798(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003E5D60[];
extern char D_006EC3E8[];
extern char D_006EC530[];

void *FUN_00398710(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EC3E8;

    if (*(int *)D_006EC3E8 == 0)
    {
        FUN_0039a798();

        new_var = D_003E5D60;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006EC530
        );
    }

    return new_var2;
}
