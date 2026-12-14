typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_00397c58(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003F98B8[];
extern char D_006E9CB8[];
extern char D_006E9CC8[];

void *FUN_00397cb8(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006E9CB8;

    if (*(int *)D_006E9CB8 == 0)
    {
        FUN_00397c58();

        new_var = D_003F98B8;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006E9CC8
        );
    }

    return new_var2;
}
