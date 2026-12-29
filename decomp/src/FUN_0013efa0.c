/* FUN_0013efa0: construtor de EffectPlaySound. Tempos em segundos viram quadros.
 * Nomes sao hipoteses. */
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

typedef struct Ref {
    char p00[0xC];
    void *ptr;           /* 0x0C */
} Ref;

typedef struct Handle {
    Ref *ref;
} Handle;

typedef struct V3 { f32 x, y, z; } V3;

/* EffectPlaySound */
typedef struct Self {
    s32 f00;
    Handle actor;        /* 0x04 */
    VEnt *vt;            /* 0x08 */
    s32 keep;            /* 0x0C */
    s32 has_pos;         /* 0x10 */
    s32 stop_dead;       /* 0x14 */
    char *file;          /* 0x18 */
    char *bank;          /* 0x1C */
    s32 delay;           /* 0x20 */
    s32 time;            /* 0x24 */
    s32 voice;           /* 0x28 */
    V3 pos;              /* 0x2C */
} Self;

extern VEnt D_003B1D60[];
extern void Effect_construct(Self *, void *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

Self *EffectPlaySound_construct(Self *self, void *actor, char *bank, char *file, V3 *pos, s32 keep, s32 stop_dead,
                   f32 delay, f32 time)
{
    Effect_construct(self, actor);
    self->vt = D_003B1D60;
    self->keep = keep;
    self->has_pos = pos != 0;
    self->stop_dead = stop_dead;
    self->file = file;
    self->bank = bank;
    self->delay = delay * 60.0f;
    self->time = time * 60.0f;
    self->voice = -1;
    if (pos)
        self->pos = *pos;
    else
        v3_set(&self->pos, 0.0f, 0.0f, 0.0f);
    return self;
}
