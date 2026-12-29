/* func_00274C10: b e um alvo valido para a (vivo, de outro grupo). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

extern s64 actor_get_flags(void *);

s32 Creature_v43(void *a, void *b) {
    s64 m;

    if (b == 0) return 0;
    if (b == a) return 0;
    if (!(actor_get_flags(b) & 0x180000)) return 0;
    if (actor_get_flags(b) & 0x800008) return 0;
    m = actor_get_flags(a);
    m &= actor_get_flags(b);
    m &= ((s64)0xF000 << 21);
    if (m) return 0;
    actor_get_flags(b);
    return 1;
}
