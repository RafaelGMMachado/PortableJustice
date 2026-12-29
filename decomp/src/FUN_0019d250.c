#include "../include/function_names.h"
extern int lib_strlen(char *);
extern void lib_strcat(char *, char *);

void FUN_0019d250(char *dst, char *src)
{
    int n = lib_strlen(dst);
    if ((unsigned int)(n + lib_strlen(src)) < 0x100)
        lib_strcat(dst, src);
}
