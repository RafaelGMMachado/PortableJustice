typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_0038e010(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003D89C8[];
extern char D_006EB320[];
extern char D_006EB310[];

void *FUN_0038e098(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EB320;

    if (*(int *)D_006EB320 == 0)
    {
        FUN_0038e010();

        new_var = D_003D89C8;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006EB310
        );
    }

    return new_var2;
}
