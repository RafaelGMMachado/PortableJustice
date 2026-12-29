#include "../include/function_names.h"
extern void lib_strncpy(char *, char *, int);

void FUN_0016e988(char *o, int mode, char *s)
{
    *(int *)(o + 0x75C) = mode;
    if (s) {
        lib_strncpy(o + 0x760, s, 0x100);
        o[0x860] = 0;
    } else {
        o[0x760] = 0;
    }
}
