#include "../include/function_names.h"
#include "../include/common.h"

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

void FUN_00258c18(void *o)
{
    FUN_00188fd0(o, (actor_get_flags(o) & ((s64)-0x228201)) | 0x10);
}
