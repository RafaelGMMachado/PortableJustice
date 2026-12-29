/* FUN_00207f08: destrutor (g++ 2.95) de SpellBatSwarm; remove o enxame e solta os três handles. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8B48, 4");

typedef struct SpellBatSwarm {
    /* 0x00 */ char p0[0x2C];
    /* 0x2C */ char *vt;
    /* 0x30 */ char p30[0x1C];
    /* 0x4C */ s32 swarm;
    /* 0x50 */ s32 target;
    /* 0x54 */ s32 shot;
} SpellBatSwarm;

extern char D_003B94B0[];
extern s32 D_003F8B48;
extern void *handle_target(s32 *);
extern void FUN_00182110(void *);
extern void handle_set(s32 *, void *);
extern void list_free_all(s32 *);
extern void Spell_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

void SpellBatSwarm_destroy(SpellBatSwarm *self, s32 flags)
{
    s32 *h = &self->swarm;

    self->vt = D_003B94B0;
    D_003F8B48 = 0;
    if (*h != 0) {
        FUN_00182110(handle_target(h));
        handle_set(h, 0);
    }
    list_free_all(&self->shot);
    list_free_all(&self->target);
    list_free_all(h);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
