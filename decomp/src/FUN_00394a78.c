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

extern char D_003E37A8[];
extern char D_006EBE60[];
extern char D_006EBE50[];

void *FUN_00394a78(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EBE60;

    if (*(int *)D_006EBE60 == 0)
    {
        FUN_003949c0();

        new_var = D_003E37A8;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006EBE50
        );
    }

    return new_var2;
}
