/* Troca o estado do objeto; no estado 2 solta o som/efeito preso a ele. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Self {
    VEnt *vt;
    char pad4[0x58];
    s32 state;      /* 0x5C */
    char pad60[4];
    s32 f64;
    s32 sound;      /* 0x68 */
    char pad6C[4];
    void *effect;   /* 0x70 */
} Self;

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_001a4038(s32);
extern void FUN_001a4640(void *, V3 *, f32);

static inline V3 *get_pos(Self *o)
{
    VEnt *e = &o->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

void FUN_002a8330(Self *self, s32 state)
{
    self->state = state;
    if (state == 2) {
        FUN_00188fd0(self, actor_get_flags(self) & ~((s64)0x8000 << 26));
        if (self->f64) {
            if (self->effect) {
                V3 v = *get_pos(self);

                FUN_001a4640(self->effect, &v, 1.0f);
            }
            if (self->sound != -1) {
                FUN_001a4038(self->sound);
                self->sound = -1;
            }
        }
    } else {
        FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 26));
    }
}
