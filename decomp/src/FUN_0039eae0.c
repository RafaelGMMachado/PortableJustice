typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_0039a480(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003EB660[];
extern char D_006ECA60[];
extern char D_006EC640[];

void *FUN_0039eae0(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006ECA60;

    if (*(int *)D_006ECA60 == 0)
    {
        FUN_0039a480();

        new_var = D_003EB660;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006EC640
        );
    }

    return new_var2;
}
