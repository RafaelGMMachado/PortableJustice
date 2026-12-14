typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_00382728(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003CB448[];
extern char D_006E9F60[];
extern char D_006E9F50[];

void *FUN_00382778(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006E9F60;

    if (*(int *)D_006E9F60 == 0)
    {
        FUN_00382728();

        new_var = D_003CB448;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006E9F50
        );
    }

    return new_var2;
}
