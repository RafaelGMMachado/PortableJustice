/* FUN_00134c88: EffectRecycleActor, atualizacao por quadro: quando o ator morreu e a animacao de
 * morte (0x12) acabou, revive o ator na posicao inicial. Nomes sao hipoteses. */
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

typedef struct Self {
    s32 f00;
    s32 handle;          /* 0x04 */
} Self;

typedef struct State {
    char p00[0x10];
    u8 id;               /* 0x10 */
} State;

typedef struct Track {
    char p00[6];
    u16 flags;           /* 0x06 */
} Track;

extern void *handle_target(s32 *);
extern s64 actor_get_flags(void *);
extern void FUN_00258558(void *);
extern void FUN_00258288(void *);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

s32 EffectRecycleActor_v2(Self *self)
{
    s32 *h = &self->handle;

    if (actor_get_flags(handle_target(h)) & 0x800000) {
        if (((State *)vobj(vobj(vobj(handle_target(h), 36), 7), 10))->id == 0x12
            && (((Track *)vobj(vobj(vobj(handle_target(h), 36), 8), 11))->flags & 0x80)) {
            Obj *o = handle_target(h);

            FUN_00258558(o);
            FUN_00258288(o);
            {
                VEnt *e = &o->vt[2];
                void *t = (char *)o + e->delta;

                ((void (*)(void *, void *))e->fn)(t, vobj(vobj(vobj(o, 36), 13), 11));
            }
        }
    }
    return 1;
}
