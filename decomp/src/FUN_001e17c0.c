#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7278, 4");

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { void *p; } Handle;
typedef struct { f32 x, y, z; } V3;
typedef struct Node { char pad[0xC]; void *id; } Node;
typedef struct { Node *p; } NodeHandle;

typedef struct Actor {
    VEnt *vt;
    char pad4[0x364];
    s32 slot;
    char pad36C[0x70];
    s32 f3DC;
} Actor;

typedef struct Self {
    char pad0[0x13C];
    Actor *actor;
    char pad140[0xC];
    NodeHandle target;
    char pad150[0x24];
    s32 timer;
    char pad178[4];
    s32 flags;
    char pad180[0x6C];
    NodeHandle f1EC;
} Self;

typedef struct { s32 kind; char pad[0xB4]; } Slot;

typedef void *(*GetFn)(void *);

extern struct { u32 seed; } D_003F7278;
extern Slot D_006C2D60[];

extern Base *handle_target(void *);
extern s64 actor_get_flags(Base *);
extern s32 FUN_001c76f0(Actor *);
extern s32 FUN_001e1aa0(Self *);
extern s32 FUN_001e28b0(Self *);
extern s32 FUN_001e2288(Self *);
extern s32 FUN_001e2428(Self *);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline void *vget(void *p, s32 off)
{
    Base *o = (Base *)p;
    VEnt *e = VENT(o, off);
    return ((GetFn)e->f)(SELFP(o, e));
}

static inline s64 actor_flags(Actor *a)
{
    return actor_get_flags(handle_target(vget(vget(a, 0x128), 0x18)));
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline s32 same_node(NodeHandle *a, NodeHandle *b)
{
    s32 r = 0;

    if (a->p && b->p)
        r = a->p->id == b->p->id;
    return r;
}

static inline f32 rndf(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * (1.0f / 65536.0f);
}

/* Passo da IA: decide o proximo estado conforme alvo, distancia e tempo (nomes sao hipoteses). */
s32 FUN_001e17c0(Self *self)
{
    if (FUN_001c76f0(self->actor) && (actor_flags(self->actor) & ((s64)0x8000 << 19)))
        return 0;
    if (!FUN_001e1aa0(self))
        self->flags &= ~1;
    if (FUN_001e28b0(self))
        return 1;
    if (FUN_001c76f0(self->actor)) {
        NodeHandle *h = &self->target;

        if (h->p) {
            V3 *to = (V3 *)vget(handle_target(h), 0x8);
            V3 *from = (V3 *)vget(self->actor, 0x8);
            V3 d;
            f32 dist;

            v3_set(&d, to->x - from->x, to->y - from->y, to->z - from->z);
            dist = d.x * d.x + d.y * d.y;
            if (same_node(&self->f1EC, &self->target))
                goto attack;
            if (actor_flags(self->actor) & ((s64)0x8000 << 21))
                goto attack;
            if (dist > 2304.0f && rndf() < 0.35f)
                goto attack;
        }
        if (self->timer >= 0x12D) {
        attack:
            self->flags = (self->flags & ~0x1E) | 0xB;
            return 1;
        }
    } else {
        if (FUN_001e2288(self))
            return 1;
    }
    if (FUN_001e2428(self))
        return 1;
    if (!self->target.p)
        return 0;
    if (!self->actor->f3DC || D_006C2D60[self->actor->slot].kind != 2) {
        self->flags = (self->flags & ~0x1E) | 3;
        return 1;
    }
    return 0;
}
