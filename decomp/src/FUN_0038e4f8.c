typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_0038e3f0(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003D9C38[];
extern char D_006EB3C0[];
extern char D_006EB390[];

void *FUN_0038e4f8(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EB3C0;

    if (*(int *)D_006EB3C0 == 0)
    {
        FUN_0038e3f0();

        new_var = D_003D9C38;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006EB390
        );
    }

    return new_var2;
}
