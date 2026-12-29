#include "../include/function_names.h"
extern void FUN_00148668(char *, char *, int);
struct E { char s[0x80]; short n; };
struct O { char p[0xF14]; struct E e[4]; };

int StringManagerImpl_v6(struct O *self, unsigned int i, char *src)
{
    if (i >= 4)
        return 0;
    FUN_00148668(self->e[i].s, src, 0x40);
    self->e[i].n = 0;
    return 1;
}
