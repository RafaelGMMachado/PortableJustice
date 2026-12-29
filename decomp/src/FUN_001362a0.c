/* FUN_001362a0: construtor de EffectE7L1RecycleOneshot: guarda o ponto de volta e deixa os dois
 * objetos fora de cena. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

/* EffectE7L1RecycleOneshot */
typedef struct Self {
    s32 f00;
    s32 actor;           /* 0x04 */
    VEnt *vt;            /* 0x08 */
    s32 spot;            /* 0x0C */
    s32 tick;            /* 0x10 */
} Self;

extern VEnt D_003B30E0[];
extern void Effect_construct(Self *, void *);
extern void handle_set(s32 *, void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00181ce8(void *);

Self *EffectE7L1RecycleOneshot_construct(Self *self, void *actor, void *spot)
{
    Effect_construct(self, actor);
    self->vt = D_003B30E0;
    self->spot = 0;
    handle_set(&self->spot, spot);
    self->tick = 0;
    FUN_00188fd0(actor, actor_get_flags(actor) | 0x200);
    if (!(actor_get_flags(actor) & 0x10))
        FUN_00181ce8(actor);
    if (!(actor_get_flags(spot) & 0x10))
        FUN_00181ce8(spot);
    return self;
}
