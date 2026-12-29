#include "../include/function_names.h"
#include "../include/common.h"
typedef struct A { char pad[0x1D0]; s64 flags; } A;
s64 actor_get_flags(void *a0);
void Creature_v26(A *arg0, s32 a1, void *arg2) {
    if (arg2 != 0 && (actor_get_flags(arg2) & 0x100000)) arg0->flags |= ((s64)0x8000 << 18);
}
