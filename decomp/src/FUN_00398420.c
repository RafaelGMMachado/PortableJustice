typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_0039a428(void);
s32 FUN_00345c10(void *, char *, char *);

extern char D_003E5C80[];
extern char D_006EC368[];
extern char D_006EC520[];

void *FUN_00398420(void)
{
    char *new_var2;
    char *new_var;

    new_var2 = D_006EC368;

    if (*(int *)D_006EC368 == 0)
    {
        FUN_0039a428();

        new_var = D_003E5C80;

        FUN_00345c10(
            new_var2,
            new_var,
            D_006EC520
        );
    }

    return new_var2;
}
