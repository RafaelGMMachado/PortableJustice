#include "../include/function_names.h"
#include "../include/common.h"
extern s64 actor_get_flags(void *);
extern s32 D_003F7598;

s32 Creature_v45(void *a, void *b) {
    s32 r;
    s64 m;
    if (b == 0) return 0;
    if (b == a) return 0;
    if (!(actor_get_flags(b) & 0x180000)) return 0;
    if (D_003F7598 != 0 && (actor_get_flags(a) & 0x100000) && (actor_get_flags(b) & 0x100000))
        return 0;
    if (actor_get_flags(b) & 0x800008) return 0;
    m = actor_get_flags(a);
    m &= actor_get_flags(b);
    m &= ((s64)0xF000 << 21);
    r = 1;
    if (!m) r = 0;
    return r;
}
