/* FUN_003135f0: reacao do personagem a um golpe: ajusta o dano e o empurrao conforme as flags.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F9E18, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;
} Actor;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Hit {
    s32 x0;
    Handle h;               /* 0x04 */
    f32 power;              /* 0x08 */
    s32 xC;
    s32 flags;              /* 0x10 */
    V3 push;                /* 0x14 */
} Hit;

typedef struct Obj {
    VE *vt;                 /* 0x000 */
    char p4[0x488];
    s32 x48C;               /* 0x48C */
    s32 x490;
    s32 guard;              /* 0x494 */
    s32 x498;
    char p49C[8];
    s32 x4A4;               /* 0x4A4 */
    char p4A8[8];
    s32 state;              /* 0x4B0 */
    char p4B4[0x14];
    s32 armor;              /* 0x4C8 */
    f32 knock;              /* 0x4CC */
} Obj;

typedef Actor *(*ObjFn)(void *);
typedef f32 (*FloatFn)(void *);
typedef V3 *(*PosFn)(void *);

extern Actor *handle_target(Handle *h);
extern void FUN_00313dd0(Obj *self, V3 *pos);
extern void ScriptActor_v30(Obj *self, Hit *hit);
extern void FUN_00314f10(Obj *self);
extern struct { f32 v; } D_003F9E18;
extern V3 D_004D5838[];

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline Actor *stats(Obj *o) {
    VE *e = VENT(o, 41);
    return ((ObjFn)e->f)(THIS(o, e));
}

static inline f32 get_float(Actor *a, s32 n) {
    VE *e = VENT(a, n);
    return ((FloatFn)e->f)(THIS(a, e));
}

static inline void face(Obj *self, Hit *hit) {
    Actor *a = handle_target(&hit->h);
    VE *e = VENT(a, 1);
    V3 pos;

    pos = *((PosFn)e->f)(THIS(a, e));
    FUN_00313dd0(self, &pos);
    ScriptActor_v30(self, hit);
}

void boss_Doomsday_v30(Obj *self, Hit *hit) {
    f32 off = 0.0f;

    if (hit->flags & 0x2000000) {
        if (self->guard)
            hit->flags = 0x2010000;
        else
            hit->flags = 0x10000;
        self->armor = (s32)(get_float(stats(self), 11) - off);
        hit->power = D_003F9E18.v;
        face(self, hit);
        return;
    }
    if (self->guard) {
        if (hit->flags & 0x7C000000) {
            off = get_float(stats(self), 9) * 0.1f;
            self->armor = (s32)(get_float(stats(self), 11) - off);
            hit->power = off;
            hit->flags = 0x10000;
            face(self, hit);
            return;
        }
    } else if (self->state != 11) {
        hit->power *= 0.2f;
    }
    hit->push = D_004D5838[0];
    hit->flags &= 0x83FFFFFF;
    if (self->x4A4)
        FUN_00314f10(self);
    else if (!self->x48C && !self->guard && !self->x498 && self->state != 11 && self->state != 12)
        {
            f32 p = hit->power;
            self->knock += p;
        }
    ScriptActor_v30(self, hit);
}
