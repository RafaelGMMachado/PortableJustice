typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_00398978(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003EA848[];
extern char D_006EC930[];
extern char D_006EC450[];

void *FUN_0039c938(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EC930;

    if (*(int *)D_006EC930 == 0)
    {
        FUN_00398978();

        new_var = D_003EA848;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006EC450
        );
    }

    return new_var2;
}
