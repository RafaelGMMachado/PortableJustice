#include "../include/function_names.h"
#include "../include/common.h"

#define GROUP_MASK ((u64)0xF000 << 21)
#define SKIP_MASK ((u64)0xC000 << 19)

extern u64 actor_get_flags(void *);

int GameObject_v43(void *a, void *b)
{
    if (b) {
        u64 x = actor_get_flags(a) & GROUP_MASK;
        u64 y = actor_get_flags(b) & GROUP_MASK;

        if (x == y)
            return 0;
        if (!(x & SKIP_MASK) && !(y & SKIP_MASK))
            goto one; /* return 1 no fim: senão o jump.c sobe o li v0,1 e o and cai em v1 */
    }
    return 0;
one:
    return 1;
}
