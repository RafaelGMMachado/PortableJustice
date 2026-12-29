#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct VEnt { s16 d; s16 pad; void (*f)(void *, void *); } VEnt;
typedef struct VTbl { u8 pad[0x10]; VEnt e; } VTbl;
typedef struct State { u8 pad[0x8]; VTbl *vt; } State;
typedef struct Owner { u8 pad[0x59]; u8 f59; } Owner;
typedef struct Self {
    Owner *owner;
    u8 pad04[0x10C];
    State *states[8];
    u8 pad130[4];
    s32 cur;    /* 0x134 */
    s32 next;   /* 0x138 */
} Self;

static inline s32 lim(s32 n) { return n >= 8; }

void GuardianAttackState_v1(Self *self) {
    s32 n = self->next;
    State *s;
    self->cur = n;
    if (n < 0 || lim(n)) {
        self->owner->f59 = 0;
        return;
    }
    s = self->states[n];
    s->vt->e.f((u8 *) s + s->vt->e.d, self->owner);
}
