#include "../include/common.h"

extern s64 FUN_00188fc8(void *);
extern void FUN_00188fd0(void *, s64);

void FUN_00258c18(void *o)
{
    FUN_00188fd0(o, (FUN_00188fc8(o) & ((s64)-0x228201)) | 0x10);
}
