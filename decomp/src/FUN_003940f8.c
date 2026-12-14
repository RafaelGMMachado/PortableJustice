typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_003887f0(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003E2F60[];
extern char D_006EBE10[];
extern char D_006E9C88[];

void *FUN_003940f8(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EBE10;

    if (*(int *)D_006EBE10 == 0)
    {
        FUN_003887f0();

        new_var = D_003E2F60;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006E9C88
        );
    }

    return new_var2;
}
