/* Comando de script: liga ou desliga o bit 0x200 das flags de um objeto. */
#include "../include/function_names.h"
#include "../include/common.h"

extern void FUN_0019d198(void *tmp, void *ctx, s32 value);
extern void *FUN_0019d240(void *tmp);
extern void *FUN_00184158(void *name);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);

s32 script_setNoCollide(void *ctx, s32 *args)
{
    char tmp[0x110];
    void *o;

    FUN_0019d198(tmp, ctx, args[1]);
    o = FUN_00184158(FUN_0019d240(tmp));
    if (args[2])
        FUN_00188fd0(o, actor_get_flags(o) | 0x200);
    else
        FUN_00188fd0(o, actor_get_flags(o) & ~0x200);
    return 0;
}
