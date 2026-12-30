#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

/* Dispara um evento (id 0x15C4394A) no ator quando as flags permitem (hipotese). */
struct Obj__FUN_0028c5f8 {
    char p0[0x14];
    s32 f14;
};
extern s64 actor_get_flags(void *actor);
extern s32 FUN_0021c210(void *actor);
#ifdef __mips__
extern void FUN_0011eb58(void *actor, s64 mask, s32 value, s32 *id);
#else
extern void FUN_0011eb58(void *actor, TargetMask mask, s32 value, s32 *id);
#endif

void MindControlEffect_v6(struct Obj__FUN_0028c5f8 *self, s32 unused, void *actor)
{
    s32 id;

    if (actor_get_flags(actor) & ((s64)0x8000 << 21)) {
        if (!(actor_get_flags(actor) & 0x40000000)) {
            if (!FUN_0021c210(actor)) {
                id = 0x15C4394A;
                FUN_0011eb58(actor, (s64)0x8000 << 20, self->f14, &id);
            }
        }
    }
}
