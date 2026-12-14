typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_003949c0(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003E5DA8[];
extern char D_006EC410[];
extern char D_006EBE50[];

void *FUN_003987d0(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EC410;

    if (*(int *)D_006EC410 == 0)
    {
        FUN_003949c0();

        new_var = D_003E5DA8;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006EBE50
        );
    }

    return new_var2;
}
