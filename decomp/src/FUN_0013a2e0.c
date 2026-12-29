/* FUN_0013a2e0: EffectSonicAttack, atualizacao: no primeiro quadro dispara, tres vezes, quatro
 * raios em cruz a partir do peito do ator; dura 51 quadros. Nomes sao hipoteses. */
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

typedef struct Beam {
    char p00[0x10];
    VEnt *vt;            /* 0x10 */
} Beam;

typedef struct Self {
    s32 f00;
    s32 handle;          /* 0x04 */
    VEnt *vt;            /* 0x08 */
    s32 tick;            /* 0x0C */
    Beam *beam;          /* 0x10 */
} Self;

extern void *handle_target(s32 *);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void fire(Beam *b, V3 *pos, V3 *t, f32 x, f32 y, f32 z)
{
    VEnt *e = &b->vt[3];
    void *o = (char *)b + e->delta;

    v3_set(t, x, y, z);
    ((void (*)(void *, V3 *, V3 *))e->fn)(o, pos, t);
}

/* delete self: destrutor virtual (vptr em +8) com 3 */
static inline void self_delete(Self *self)
{
    if (self) {
        VEnt *e = &self->vt[21];

        ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
    }
}

s32 EffectSonicAttack_v2(Self *self)
{
    V3 pos;
    V3 t;
    s32 i;

    if (++self->tick < 2) {
        for (i = 0; i < 3; i++) {
            V3 *p = (V3 *)vobj(handle_target(&self->handle), 1);

            v3_set(&t, 0.0f, 0.0f, 84.0f);
            v3_add(&pos, p, &t);
            fire(self->beam, &pos, &t, 1.0f, 0.0f, 0.0f);
            fire(self->beam, &pos, &t, 0.0f, 1.0f, 0.0f);
            fire(self->beam, &pos, &t, -1.0f, 0.0f, 0.0f);
            fire(self->beam, &pos, &t, 0.0f, -1.0f, 0.0f);
        }
    }
    if (self->tick >= 51) {
        self_delete(self);
        return 0;
    }
    return 1;
}
