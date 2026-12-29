/* StandardAnimation: avança a animação e converte o deslocamento para velocidade. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Self {
    void *vt;
    char anim[0x108];   /* 0x4 */
    V2 vel;             /* 0x10C */
    s32 f114;
    s32 result;         /* 0x118 */
} Self;

extern short anim_advance(void *, f32, V3 *, V2 *, void *);
extern s64 actor_get_flags(void *);
extern void FUN_00108610(void *);

static inline V3 *get_pos(Obj *o)
{
    VEnt *e = &o->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 get_speed(Obj *o)
{
    VEnt *e = &o->vt[15];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v2_scale(V2 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
}

void StandardAnimation_v2(Self *self, Obj **h, f32 dt)
{
    Obj *o = *h;
    V3 pos = *get_pos(o);

    self->result = anim_advance(self->anim, dt, &pos, &self->vel, &self->f114);
    v2_scale(&self->vel, get_speed(o) * 60.0f * dt);
    if (!(actor_get_flags(*h) & 0x10))
        FUN_00108610(self->anim);
}
