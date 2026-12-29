#include "../include/function_names.h"
#include "../include/common.h"

extern s64 actor_get_flags(void *);

static inline s32 has_flags(void *o, s64 mask)
{
    return (actor_get_flags(o) & mask) != 0;
}

s32 boss_WMLeaderFusionGenerator_v43(void *self, void *obj)
{
    s32 r = 0;

    if (obj != 0)
        r = has_flags(obj, (s64)0x50001 << 20);
    return r;
}
