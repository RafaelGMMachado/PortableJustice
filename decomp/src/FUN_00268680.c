#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Timer {
    char pad0[0x10];
    s64 flags;
    char pad18[4];
    f32 time;
} Timer;

typedef struct Step {
    char pad0[8];
    f32 dt;
} Step;

typedef struct Self {
    char pad0[0x58];
    char anim[0x308 - 0x58];
    Timer timer;
    char ai[4];
} Self;

extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern void StandardEffects_v9(void *, Step *);
extern void ImmobileBehavior_v3(void *, Step *);

void TileActor_v30(Self *self, Step *step)
{
    Timer *t = &self->timer;

    if (!(t->flags & ((s64)1 << 32))) {
        StandardEffects_v9(self->ai, step);
        if (t->time > 0.0f) {
            t->time -= step->dt;
            if (step->dt > 0.0f && t->time > 0.0f) {
                FUN_00188fd0(self, actor_get_flags(self) | 0x400000);
            } else if (t->time <= 0.0f) {
                FUN_00188fd0(self, actor_get_flags(self) | 0x02800200);
            }
        }
        ImmobileBehavior_v3(self->anim, step);
    }
}
