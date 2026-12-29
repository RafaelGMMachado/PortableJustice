#include "../include/function_names.h"
extern void lib_strcpy(char *, char *);

char *FUN_001a5ad0(char *self, char *a, char *b)
{
    *(int *)(self + 0x40) = -1;
    lib_strcpy(self, a);
    lib_strcpy(self + 0x20, b);
    return self;
}
