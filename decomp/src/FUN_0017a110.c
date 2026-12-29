#include "../include/function_names.h"
extern void lib_strcpy(char *, char *);
extern int lib_strlen(char *);

void FUN_0017a110(char *d, char *s, int c)
{
    lib_strcpy(d, s);
    d += lib_strlen(d) + 1;
    *d = c;
}
