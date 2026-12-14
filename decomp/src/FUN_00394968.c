typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_00393b28(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003E3438[];
extern char D_006EBE40[];
extern char D_006EBD60[];

void *FUN_00394968(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EBE40;

    if (*(int *)D_006EBE40 == 0)
    {
        FUN_00393b28();

        new_var = D_003E3438;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006EBD60
        );
    }

    return new_var2;
}
