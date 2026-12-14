typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_00394828(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003DE358[];
extern char D_006EB970[];
extern char D_006EB980[];

void *FUN_00391a88(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EB970;

    if (*(int *)D_006EB970 == 0)
    {
        FUN_00394828();

        new_var = D_003DE358;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006EB980
        );
    }

    return new_var2;
}
