
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern char D_003C2F80[];

s32 FUN_002bf9f8(void);
void FUN_00174b78(void *a0);
void FUN_0017c7e8(void *a0);

void FUN_002bf9a0(char *self, s32 flags)
{
    *(char **)self = D_003C2F80;

    FUN_002bf9f8();

    FUN_00174b78(self + 4);

    if (flags & 1)
    {
        FUN_0017c7e8(self);
    }
}
