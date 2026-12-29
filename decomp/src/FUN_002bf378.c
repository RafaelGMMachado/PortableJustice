#include "../include/function_names.h"
#include "../include/common.h"
extern char D_003C3088[];
extern void IModel_construct_003955e8(char *);

char *StandardModel_construct_002bf378(char *o)
{
    IModel_construct_003955e8(o);
    *(char **)o = D_003C3088;
    *(float *)(o + 0x2C) = 1.0f;
    *(s64 *)(o + 8) = 0;
    *(int *)(o + 0x10) = 0;
    *(int *)(o + 0x14) = 0;
    *(int *)(o + 0x18) = 0;
    *(int *)(o + 0x1C) = 0;
    *(int *)(o + 0x20) = 0;
    *(char *)(o + 0x24) = 0;
    *(int *)(o + 0x28) = 0;
    return o;
}
