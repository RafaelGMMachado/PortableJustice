#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s16 delta; s16 index; s32 (*fn)(void *, s32); } VEnt;
typedef struct { u8 pad0[0xC]; VEnt *vt; } State;
typedef struct { u8 pad0[0x6F8]; } ActorBase;
typedef struct {
    u8 pad0[0x21C];
    s16 h21C;
    u8 pad21E[0x6F8 - 0x21E];
    u8 f6F8[0x72C - 0x6F8];
    State *states[(0x784 - 0x72C) / 4];
    s32 cur;
    s32 def;
    s32 mode;
} Actor;
typedef struct { u8 pad0[8]; s32 level; void *skill; Actor *owner; u8 pad14[0x10]; s32 next; } Spell;

extern Spell *FUN_001d2720(void *);
extern void FUN_001d2718(void *, Spell *);
extern s16 FUN_0019e4e8(void *, s32);
extern void FUN_001d25b0(void *);
extern void FUN_001c4ff0(Actor *);

static inline s32 ne(s32 a, s32 b) { return a != b; }
static inline s32 can_leave(s32 m) {
    return ne(m, 4) && ne(m, 3) && ne(m, 12);
}
static inline void set_mode(Actor *a, s32 m) {
    State *s;
    VEnt *e;
    if (m == -2) m = a->def;
    s = a->states[a->cur];
    e = &s->vt[5];
    if (e->fn((char *)s + e->delta, m)) a->mode = m;
}

void Spell_v6(Spell *self) {
    if (FUN_001d2720(self->owner->f6F8) == self) {
        FUN_001d2718(self->owner->f6F8, 0);
        self->owner->h21C = FUN_0019e4e8(self->skill, self->level);
        FUN_001d25b0(self->owner->f6F8);
        /* volatile: o original rele self->owner depois do teste (o gcse juntaria as duas cargas); forma real do C++ desconhecida */
        if (can_leave((*(Actor *volatile *)&self->owner)->mode)) set_mode(self->owner, self->next);
        FUN_001c4ff0(self->owner);
    }
}
