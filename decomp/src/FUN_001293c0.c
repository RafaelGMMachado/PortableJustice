/* FUN_001293c0: construtor de EffectSimpleShockwave. Nomes sao hipoteses. */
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

typedef struct V3 { f32 x, y, z; } V3;

/* EffectSimpleShockwave */
typedef struct Self {
    s32 f00;
    s32 actor;           /* 0x04 */
    VEnt *vt;            /* 0x08 */
    V3 pos;              /* 0x0C */
    f32 max;             /* 0x18 */
    f32 radius;          /* 0x1C */
    f32 speed;           /* 0x20 */
    s32 step;            /* 0x24 */
    s32 period;          /* 0x28 */
    void *emitter;       /* 0x2C */
    s32 tick;            /* 0x30 */
    s32 inward;          /* 0x34 */
} Self;

extern VEnt D_003B48B0[];
extern void Effect_construct(Self *, void *);

Self *EffectSimpleShockwave_construct(Self *self, void *actor, V3 *pos, f32 max, f32 speed, s32 step, s32 period,
                   void *emitter, s32 inward)
{
    Effect_construct(self, actor);
    self->vt = D_003B48B0;
    self->pos = *pos;
    self->max = max;
    self->radius = 0.0f;
    self->speed = speed;
    self->step = step;
    self->period = period;
    self->emitter = emitter;
    self->tick = 0;
    self->inward = inward;
    if (inward)
        self->radius = max;
    return self;
}
