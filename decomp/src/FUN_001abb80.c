#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 f0; s32 f4; struct VEnt *vt; } Power;
typedef struct {
    char pad0[0x30];
    f32 f30;
    f32 f34;
    char pad38[0x8];
    s16 f40;
    s16 f42;
    char pad44[0x28];
    Obj *actor; /* 0x6C */
} Hero;

extern s16 FUN_001ab2d0(Hero *hero, s32 flag);
extern f32 FUN_001ab4b0(Hero *hero, s32 flag);
extern void *EffectPlayerRegenerate_type(void);

#define VCALL(o, n, type) ((type)(o)->vt[n].fn)((char *)(o) + (o)->vt[n].delta

static inline Obj *components(Obj *o)
{
    struct VEnt *e = &o->vt[42];
    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline Power *find(Obj *o)
{
    struct VEnt *e = &o->vt[4];
    char *p = (char *)o + e->delta;
    return ((Power *(*)(void *, void *))e->fn)(p, EffectPlayerRegenerate_type());
}

static inline void set_i(Power *o, struct VEnt *e, s32 v)
{
    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

static inline void set_f(Power *o, struct VEnt *e, f32 v)
{
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

void FUN_001abb80(Hero *hero)
{
    Power *p = find(components(hero->actor));

    if (p) {
        hero->f40 = FUN_001ab2d0(hero, 1);
        hero->f30 = FUN_001ab4b0(hero, 1);
        hero->f42 = FUN_001ab2d0(hero, 0);
        hero->f34 = FUN_001ab4b0(hero, 0);
        set_i(p, &p->vt[24], hero->f40);
        set_i(p, &p->vt[25], hero->f40);
        set_f(p, &p->vt[27], hero->f30);
        set_i(p, &p->vt[33], hero->f42);
        set_i(p, &p->vt[32], hero->f42);
        set_f(p, &p->vt[37], hero->f34);
        set_i(p, &p->vt[34], 0);
    }
}
