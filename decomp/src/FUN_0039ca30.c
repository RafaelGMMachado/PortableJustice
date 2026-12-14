typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_00398370(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003EA898[];
extern char D_006EC950[];
extern char D_006EC348[];

void *FUN_0039ca30(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EC950;

    if (*(int *)D_006EC950 == 0)
    {
        FUN_00398370();

        new_var = D_003EA898;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006EC348
        );
    }

    return new_var2;
}
