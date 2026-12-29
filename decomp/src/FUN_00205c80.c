/* FUN_00205c80 (BatSwarm, o enxame da magia SpellBatSwarm): o alvo em +0x120 falta ou tem a flag 0x800000? */
#include "../include/function_names.h"
#include "../include/common.h"

/* enxame criado pela magia SpellBatSwarm */
typedef struct BatSwarm {
    /* 0x000 */ char p0[0x120];
    /* 0x120 */ s32 target;
} BatSwarm;

extern void *handle_target(s32 *h);
extern s64 actor_get_flags(void *obj);

s32 FUN_00205c80(BatSwarm *self)
{
    s32 *h = &self->target;

    if (*h != 0 && (actor_get_flags(handle_target(h)) & 0x800000))
        return 1;
    return self->target == 0;
}
