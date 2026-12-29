#include "../include/function_names.h"
extern void lib_strcpy(char *, char *);
extern char *lib_strchr(char *, int);

void FUN_001881c0(char *s)
{
    char buf[0x200];

    if (*s == '"') {
        lib_strcpy(buf, s + 1);
        if (lib_strchr(buf, '"'))
            *lib_strchr(buf, '"') = 0;
        lib_strcpy(s, buf);
    }
}
