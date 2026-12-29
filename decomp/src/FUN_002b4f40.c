/* FUN_002b4f40: a redoma leva dano: tira a força da vida, destrói o objeto quando ela acaba e marca o ponto
 * do impacto no efeito GLDome do dono. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE {
    s16 d;
    s16 pad;
    void *f;
} VE;

typedef struct Obj {
    VE *vt;
} Obj;

typedef struct Handle {
    void *p;
} Handle;

/* StandardCreature: componente de vida. */
typedef struct Creature {
    void *vt;           /* 0x00 */
    f32 f4;             /* 0x04 */
    s16 f8;             /* 0x08 */
    s64 f10;            /* 0x10 */
    f32 max;            /* 0x18 */
    f32 hp;             /* 0x1C */
} Creature;

typedef struct Self {
    void *vt;           /* 0x00 */
    char p4[0x54];
    Handle owner;       /* 0x58 */
    s32 f5C;
    Creature life;      /* 0x60 */
} Self;

/* Evento de dano. */
typedef struct Ev {
    s32 f0;
    Handle from;        /* 0x04 */
    f32 force;          /* 0x08 */
} Ev;

extern void FUN_00182110(Self *);
extern void *handle_target(Handle *);
extern void *Power_EffectGLDome_type(void);
extern s64 actor_get_flags(void *);
extern void FUN_001e9ce0(void *, BYREF(V3), s32);

static inline s32 ok(Handle *h) { return h->p != 0; }

static inline Obj *get_list(Obj *o)
{
    VE *e = &o->vt[42];
    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

static inline void *find_item(Obj *o)
{
    Obj *l = get_list(o);
    VE *e = &l->vt[4];
    char *t = (char *)l + e->d;

    return ((void *(*)(void *, void *))e->f)(t, Power_EffectGLDome_type());
}

static inline V3 *get_pos(Obj *o)
{
    VE *e = &o->vt[1];
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline f32 get_height(Obj *o)
{
    VE *e = &o->vt[7];
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline f32 creature_hit(Creature *c, f32 force)
{
    c->hp -= force;
    return c->hp;
}

void GLDome_v30(Self *self, Ev *ev)
{
    if (creature_hit(&self->life, ev->force) <= 0.0f)
        FUN_00182110(self);
    if (ok(&self->owner) && ok(&ev->from)) {
        void *dome = find_item((Obj *)handle_target(&self->owner));

        if (dome) {
            V3 pos = *get_pos((Obj *)handle_target(&ev->from));

            if (!(actor_get_flags(handle_target(&ev->from)) & 0x40000000))
                pos.z += get_height((Obj *)handle_target(&ev->from)) * 0.75f;
            FUN_001e9ce0(dome, BYREF_ARG(pos), 20);
        }
    }
}
