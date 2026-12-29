#include "../include/function_names.h"
extern char D_003C36A8[];
extern void ISlave_construct(char *);
extern void handle_set(char *, int);

char *StandardSlave_construct(char *o)
{
    ISlave_construct(o);
    *(int *)(o + 4) = 0;
    *(char **)o = D_003C36A8;
    handle_set(o + 4, 0);
    *(char *)(o + 0x10) = 1;
    *(int *)(o + 8) = 0;
    *(int *)(o + 0xC) = 0;
    return o;
}
