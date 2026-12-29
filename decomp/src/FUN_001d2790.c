/* FUN_001d2790: atualizacao do controlador de um ator: troca a animacao pendente, reposiciona
 * o corpo e avanca a animacao uma vez por quadro. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F736C, 16");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Move {
    char pad0[0xC];
    VEnt *vt;       /* 0x0C */
} Move;

typedef struct Actor {
    VEnt *vt;           /* 0x000 */
    char pad4[0x3A0];
    s32 frame;          /* 0x3A4 */
    char pad3A8[0x34];
    s32 f3DC;
    char pad3E0[8];
    s32 f3E8;
    char pad3EC[0x340];
    Move *moves[22];    /* 0x72C */
    s32 slot;           /* 0x784 */
    s32 pending;        /* 0x788 */
    s32 current;        /* 0x78C */
} Actor;

typedef struct State {
    char pad0[0x14];
    f32 speed;      /* 0x14 */
    s32 anim;       /* 0x18 */
} State;

typedef struct Self {
    Actor *actor;       /* 0x00 */
    char pad4[0x14];
    f32 height;         /* 0x18 */
    State *state;       /* 0x1C */
} Self;

extern s32 D_003F736C;

extern s32 FUN_001d2628(Self *);
extern void FUN_001d2af0(Self *, void *);
extern void FUN_001c5478(Actor *, s32, void *, s32);
extern void FUN_001c8be8(Actor *, f32);
extern void FUN_00186828(Actor *, V3 *, s32, s32, s32, s32);

#define VSLOT(o, n) (&((o)->vt)[n])
#define VTHIS(o, e) ((char *)(o) + (e)->delta)

static inline Obj *body(Actor *a) {
    VEnt *e = VSLOT(a, 35);

    return ((Obj *(*)(void *))e->fn)(VTHIS(a, e));
}

/* Slot 5 devolve um V3 pela convencao do g++: o ponteiro de retorno vem antes do this. */
static inline void body_pos(V3 *out, Obj *o) {
    VEnt *e = VSLOT(o, 5);

    ((void (*)(V3 *, void *))e->fn)(out, VTHIS(o, e));
}

static inline f32 body_radius(Obj *o) {
    VEnt *e = VSLOT(o, 9);

    return ((f32 (*)(void *))e->fn)(VTHIS(o, e));
}

static inline void try_switch(Actor *a) {
    s32 next = a->pending;
    Move *m = a->moves[a->slot];
    VEnt *e = VSLOT(m, 5);

    if (((s32 (*)(void *, s32))e->fn)(VTHIS(m, e), next)) {
        a->current = next;
    }
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void PlayerStateCasting_v3(Self *self, void *arg) {
    V3 d;
    V3 q;

    if (self->state == 0) {
        if (FUN_001d2628(self)) {
            Actor *a = self->actor;

            if (a->current == -1) {
                try_switch(a);
            }
        } else {
            FUN_001d2af0(self, arg);
            if (self->state == 0) {
                Obj *b;
                VEnt *e;
                char *th;

                try_switch(self->actor);
                body_pos(&d, body(self->actor));
                b = body(self->actor);
                e = VSLOT(b, 6);
                th = VTHIS(b, e);
                v3_set(&q, d.x, d.y, self->height);
                ((void (*)(void *, Actor *, V3 *))e->fn)(th, self->actor, &q);
            }
        }
    }
    if (self->actor->f3E8 != 0 && self->actor->f3DC == 0) {
        Obj *b;
        VEnt *e;
        char *th;

        v3_set(&d, 0.0f, 0.0f, 0.0f);
        b = body(self->actor);
        e = VSLOT(b, 6);
        th = VTHIS(b, e);
        {
            V3 to;
            V3 pos;
            V3 *pp = &pos;
            V3 up;

            body_pos(pp, body(self->actor));
            v3_set(&up, 0.0f, 0.0f, body_radius(body(self->actor)));
            v3_add(&to, &pos, &up);
            ((void (*)(void *, Actor *, V3 *))e->fn)(th, self->actor, &to);
            body_pos(&to, body(self->actor));
            d.z = d.z + to.z;
        }
        b = body(self->actor);
        e = VSLOT(b, 6);
        ((void (*)(void *, Actor *, V3 *))e->fn)(VTHIS(b, e), self->actor, &d);
        FUN_00186828(self->actor, &d, 0, 0, 0, 0);
    } else {
        FUN_001c5478(self->actor, self->state ? self->state->anim : 0, arg, 0);
    }
    if (self->actor->frame != D_003F736C) {
        if (self->state) {
            FUN_001c8be8(self->actor, self->state->speed);
        } else {
            FUN_001c8be8(self->actor, 1.0f);
        }
    }
}
