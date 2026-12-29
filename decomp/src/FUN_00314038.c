/* FUN_00314038: acompanha a animacao do chefe e, no passo 260, escolhe o ataque pela distancia aos dois
 * herois (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Part {
    s32 p0;
    s32 p4;
    VEnt *vt;                   /* 0x08 */
} Part;

typedef struct Actor {
    char pad0[0x30];
    VEnt *vt;                   /* 0x30 */
} Actor;

typedef struct Self {
    VEnt *vt;                   /* 0x000 */
    char pad4[0x49C];
    s32 following;              /* 0x4A0 */
    char pad4A4[0x14];
    s32 step;                   /* 0x4B8 */
    char pad4BC[0x20];
    Actor *actor;               /* 0x4DC */
} Self;

typedef struct Game {
    char pad0[0x6C];
    Obj *first;                 /* 0x06C */
    char pad70[0xB4];
    Obj *second;                /* 0x124 */
} Game;

typedef V3 *(*PosFn)(void *self);
typedef Obj *(*GetFn)(void *self);
typedef f32 (*FloatFn)(void *self);
typedef void (*SetFn)(void *self, f32 v);
typedef void (*VoidFn)(void *self);
typedef Part *(*FindFn)(void *self, s32 id);
typedef void (*StateFn)(void *self, s32 v);

extern char D_003EB200[];
extern char D_003EB4E0[];
extern char D_003EB4F8[];
extern char D_003EB510[];
extern char D_006C2D60[];

extern void FUN_002cae10(Self *self, const char *name);
extern void FUN_0013f850(Self *self, const char *a, const char *b, s32 c);
extern void FUN_002cc2f0(Self *self);
extern s32 EffectLoopedSound_type(void);
extern void FUN_002cb8b0(Self *self);
extern void FUN_00315868(Self *self, s32 v);
extern void FUN_00313a08(Self *self);
extern f32 sqrtf(f32);

#define VTHIS(o, vt, n) ((char *)(o) + (vt)[n].delta)
#define VFN(T, vt, n) ((T)(vt)[n].fn)

static inline Obj *anim(Self *s)
{
    return VFN(GetFn, s->vt, 41)(VTHIS(s, s->vt, 41));
}

static inline f32 cur(Obj *o)
{
    return VFN(FloatFn, o->vt, 11)(VTHIS(o, o->vt, 11));
}

static inline f32 length(Obj *o)
{
    return VFN(FloatFn, o->vt, 9)(VTHIS(o, o->vt, 9));
}

static inline V3 *pos_of(void *o, VEnt *vt)
{
    return VFN(PosFn, vt, 1)(VTHIS(o, vt, 1));
}

static inline f32 dist(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return sqrtf(dx * dx + dy * dy);
}

void FUN_00314038(Self *self)
{
    if (self->step == 50) {
        self->following = 1;
        FUN_002cae10(self, D_003EB4E0);
        FUN_0013f850(self, D_003EB200, D_003EB4F8, 0);
    }
    if (self->following) {
        f32 t;

        t = cur(anim(self));
        if (t < length(anim(self)) && !(self->step & 1)) {
            Obj *o = anim(self);
            VEnt *e = &o->vt[10];
            char *p = (char *)o + e->delta;

            ((SetFn)e->fn)(p, cur(anim(self)) + 8.0f);
        }
        t = cur(anim(self));
        if (length(anim(self)) < t) {
            Obj *o = anim(self);
            VEnt *e = &o->vt[10];
            char *p = (char *)o + e->delta;

            ((SetFn)e->fn)(p, length(anim(self)));
        }
        VFN(VoidFn, self->actor->vt, 2)(VTHIS(self->actor, self->actor->vt, 2));
    }
    if (self->step == 230) {
        Obj *o;
        VEnt *e;
        char *p;
        Part *part;

        self->following = 0;
        FUN_002cc2f0(self);
        FUN_002cae10(self, D_003EB510);
        o = VFN(GetFn, self->vt, 42)(VTHIS(self, self->vt, 42));
        e = &o->vt[4];
        p = (char *)o + e->delta;
        part = ((FindFn)e->fn)(p, EffectLoopedSound_type());
        if (part)
            VFN(StateFn, part->vt, 21)(VTHIS(part, part->vt, 21), 3);
    }
    if (self->step == 260) {
        Game *g = (Game *)D_006C2D60;
        f32 a;
        f32 b;

        a = dist(pos_of(g->first, g->first->vt), pos_of(self, self->vt));
        b = dist(pos_of(g->second, g->second->vt), pos_of(self, self->vt));
        if (a <= 84.0f || b <= 84.0f) {
            FUN_002cb8b0(self);
            FUN_00315868(self, 2);
        } else {
            FUN_00313a08(self);
        }
    }
}
