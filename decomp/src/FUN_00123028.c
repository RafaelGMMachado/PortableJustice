/* FUN_00123028: EffectBlink, atualizacao por quadro: apaga a parte e a acende de branco a cada
 * `period` quadros, ate `left` zerar. Nomes sao hipoteses. */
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
    VEnt *vt;            /* 0x08 */
    s32 left;            /* 0x0C */
    s32 period;          /* 0x10 */
    s32 tick;            /* 0x14 */
} Self;

extern void *handle_target(s32 *);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void set_color(Obj *o, u32 c)
{
    VEnt *e = &o->vt[11];

    ((void (*)(void *, u32))e->fn)((char *)o + e->delta, c);
}

s32 EffectBlink_v2(Self *self)
{
    if (--self->left > 0) {
        if (++self->tick < self->period) {
            set_color(vobj(handle_target(&self->handle), 39), 0);
        } else {
            self->tick = 0;
            set_color(vobj(handle_target(&self->handle), 39), 0xFFFFFF);
        }
        return 1;
    }
    return 0;
}
