#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *); } VEnt;
typedef struct State { s32 unk0; VEnt *vt; } State;
typedef struct StateMachine { s8 cur; s8 next; s8 prev; s8 pad; State **states; } StateMachine;
typedef struct Obj { char pad0[0x58]; StateMachine sm; } Obj;
typedef struct Self { Obj *obj; s32 unk4; s32 time; } Self;

extern s64 actor_get_flags(Obj *obj);
extern s32 D_003F736C;

static inline void vcall(State *s, s32 i) {
    VEnt *e = &s->vt[i];
    e->fn((char *)s + e->delta);
}

static inline void sm_change(StateMachine *m) {
    if (m->next == m->cur) {
        m->next = -1;
    }
    if (m->next != -1) {
        vcall(m->states[m->cur], 2);
        m->prev = m->cur;
        m->cur = m->next;
        m->next = -1;
        vcall(m->states[m->cur], 1);
    }
}

void WMLeaderStateShocked_v3(Self *self) {
    if (actor_get_flags(self->obj) & 0x800000) {
        self->obj->sm.next = 1;
    } else if (D_003F736C < self->time) {
        goto timeout;
    } else {
        self->obj->sm.next = 0;
    }
    sm_change(&self->obj->sm);
    vcall(self->obj->sm.states[self->obj->sm.cur], 1);
    return;
timeout:
    self->obj->sm.next = 4;
}
