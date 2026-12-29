/* Sets a flag when the strings are equal. */
#include "../include/function_names.h"
extern char D_004D5B28[];
extern char D_003F7BF8[];
extern int D_003F7B2C;
extern int lib_strcmp(const char *, const char *);
asm(".extern D_003F7B2C, 4");

void FUN_00176cf8(void)
{
    if (lib_strcmp(D_004D5B28, D_003F7BF8) == 0)
        D_003F7B2C = 1;
}
