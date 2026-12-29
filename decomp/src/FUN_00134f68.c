/* FUN_00134f68: EffectBrainiacSpiderMines, atualizacao: se a aranha morreu, revive-a no osso do
 * dono e a solta de novo; o efeito acaba em um quadro. Nomes sao hipoteses. */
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

typedef struct Self {
    s32 f00;
    s32 owner;           /* 0x04 */
    VEnt *vt;            /* 0x08 */
    s8 bone;             /* 0x0C */
    s32 mine;            /* 0x10 */
} Self;

extern void *handle_target(s32 *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00258558(void *);
extern void FUN_00258288(void *);
extern void FUN_00259670(void *, s32, V3 *);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void set_pos(Obj *o, V3 *p)
{
    VEnt *e = &o->vt[2];

    ((void (*)(void *, V3 *))e->fn)((char *)o + e->delta, p);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* delete self: destrutor virtual (vptr em +8) com 3 */
static inline void self_delete(Self *self)
{
    if (self) {
        VEnt *e = &self->vt[21];

        ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
    }
}

s32 EffectBrainiacSpiderMines_v2(Self *self)
{
    V3 p;

    if (actor_get_flags(handle_target(&self->mine)) & 0x800000) {
        FUN_00258558(handle_target(&self->mine));
        FUN_00258288(handle_target(&self->mine));
        {
            void *o = handle_target(&self->mine);

            FUN_00188fd0(o, actor_get_flags(handle_target(&self->mine)) & ~0x800000);
        }
        v3_set(&p, 0.0f, 0.0f, 0.0f);
        FUN_00259670(handle_target(&self->owner), self->bone, &p);
        set_pos(handle_target(&self->mine), &p);
        {
            Obj *o = vobj(handle_target(&self->owner), 37);
            VEnt *e = &o->vt[4];
            void *t = (char *)o + e->delta;
            void *a = handle_target(&self->owner);

            ((void (*)(void *, void *, void *))e->fn)(t, a, handle_target(&self->mine));
        }
    }
    self_delete(self);
    return 0;
}
