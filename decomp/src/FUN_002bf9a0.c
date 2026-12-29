
#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern char D_003C2F80[];

void StandardEffects_v12(char *self);
void list_free_all(void *a0);
void FUN_0017c7e8(void *a0);

void StandardEffects_destroy(char *self, s32 flags)
{
    *(char **)self = D_003C2F80;

    StandardEffects_v12(self);

    list_free_all(self + 4);

    if (flags & 1)
    {
        FUN_0017c7e8(self);
    }
}
