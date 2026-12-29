#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { f32 x, y, z; } V3;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } Obj;
typedef struct { Obj *p; } Handle;

typedef struct {
    Base *actor;
    s32 f4;
    Handle h;
} Query;

typedef struct {
    VEnt *vt;
    u8 pad4[0x11C];
    u8 f120[0x38];
    u8 f158[4];
} Self;

typedef void *(*GetFn)(void *);
typedef V3 *(*GetPosFn)(void *);
typedef void (*DirFn)(V3 *, void *);

extern void StandardAction_v4(void *, Query *);
extern s32 StandardSteering_v3(void *);
extern void StandardSteering_v2(void *);
extern Base *handle_target(Handle *);
extern short FUN_00142d70(f32, f32);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline void *vget(void *p, s32 off)
{
    Base *o = p;
    VEnt *e = VENT(o, off);
    return ((GetFn)e->f)(SELFP(o, e));
}

static inline V3 *vpos(Base *o)
{
    VEnt *e = VENT(o, 0x8);
    return ((GetPosFn)e->f)(SELFP(o, e));
}

static inline s32 has_fc(Obj *o)
{
    return o && o->fC;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

/* Encaminha a mensagem a base e dispara se o alvo estiver a frente (cone de 0x1000 = 22,5 graus; nomes sao hipoteses). */
void StandardBehavior_v4(Self *self, Query *q)
{
    Handle *h = &q->h;
    Base *actor;

    StandardAction_v4(self->f120, q);
    actor = q->actor;
    if (has_fc(h->p) && StandardSteering_v3(self->f158)) {
        Base *t = handle_target(h);

        if (handle_target((Handle *)vget(vget(vget(self, 0x48), 0x30), 0x30)) != t) {
            V3 pos, dir;
            V3 *r;
            Base *o;
            VEnt *e;
            s32 a, b;

            pos = *vpos(actor);
            {
                f32 dy = vpos(t)->y - pos.y;

                a = FUN_00142d70(dy, vpos(t)->x - pos.x);
            }
            r = &dir;
            o = vget(vget(actor, 0x120), 0x60);
            e = VENT(o, 0x28);
            ((DirFn)e->f)(r, SELFP(o, e));
            v3_sub(&dir, &dir, &pos);
            b = FUN_00142d70(dir.y, dir.x);
            {
                if (__builtin_abs((s16)(a - b)) < 0x1000)
                    StandardSteering_v2(self->f158);
            }
        }
    }
}
