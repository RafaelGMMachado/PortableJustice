/* Construtor derivado (base FUN_0027e0d8): pega dois recursos e, se houver ator, configura-o. */
#include "../include/function_names.h"
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct {
    s16 d;
    s16 i;
    void (*f)();
} VE;

typedef struct {
    s16 off;
    s16 i;
    void *ti;
} VT0;

typedef struct Actor {
    VE *vtbl;
} Actor;

typedef struct {
    char base[0x10];
    void *vtbl;
} Obj284F50;

typedef struct {
    char base[0xC8];
    s32 fC8;
} Model;

extern void ProjectileEffect_construct(void *self, Actor *actor, s32 kind);
extern void *lump_get_entry(char *name, char *sub, s32 warn);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern char D_003BF428[];
extern char D_003E4598[];
extern char D_003E45A8[];
extern char D_003E45B8[];
extern char ActorProjectile_type[];
extern char GameObject_type[];

#define VENT(o, k) (&(o)->vtbl[k])
#define VTHIS(o, e) ((char *)(o) + (e)->d)

static inline Actor *sub(Actor *a)
{
    VE *e = VENT(a, 39);
    return ((Actor *(*)(void *))e->f)(VTHIS(a, e));
}

static inline void vcall_p(Actor *o, s32 k, void *p)
{
    VE *e = VENT(o, k);
    ((void (*)(void *, void *))e->f)(VTHIS(o, e), p);
}

static inline void vcall_f(Actor *o, s32 k, f32 v)
{
    VE *e = VENT(o, k);
    ((void (*)(void *, f32))e->f)(VTHIS(o, e), v);
}

static inline Model *dcast(Actor *p)
{
    VT0 *vt = (VT0 *)p->vtbl;
    return lib_dynamic_cast(vt->ti, ActorProjectile_type, 1, (char *)p + vt->off, GameObject_type, p);
}

Obj284F50 *RoboMissleEffect_construct(Obj284F50 *self, Actor *actor, s32 kind)
{
    void *a;
    void *b;

    ProjectileEffect_construct(self, actor, kind);
    self->vtbl = D_003BF428;
    a = lump_get_entry(D_003E4598, D_003E45A8, 1);
    b = lump_get_entry(D_003E4598, D_003E45B8, 1);
    if (actor) {
        vcall_p(sub(actor), 3, a);
        vcall_p(sub(actor), 5, b);
        vcall_f(actor, 16, 2.5f);
        dcast(actor)->fC8 = 1;
    }
    return self;
}
