#include "../include/function_names.h"
#include "../include/common.h"
extern s64 actor_get_flags(char *);
extern s32 FUN_00188fd0(char *, volatile u64);

void FUN_00102420(char *o, int kind, int on)
{
    if (o != 0 && kind == 0xE) {
        if (on != 0)
            FUN_00188fd0(o, actor_get_flags(o) | 0x4000);
        else
            FUN_00188fd0(o, actor_get_flags(o) & ~0x4000);
    }
}
