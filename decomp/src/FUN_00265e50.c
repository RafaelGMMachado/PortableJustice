#include "../include/function_names.h"
typedef int s32;
extern char D_003E2D98[];
extern char D_003F9428[];
extern s32 lib_sprintf(char *, char *, s32);
extern s32 FUN_00188b10(void *, char *, s32);

s32 FUN_00265e50(void *self, s32 arg)
{
    char buffer[0x20];

    lib_sprintf(buffer, D_003E2D98, arg);
    if (FUN_00188b10(self, buffer, 0) != 0)
        return 1;
    lib_sprintf(buffer, D_003F9428, arg);
    return FUN_00188b10(self, buffer, 0) != 0;
}
