#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct VEnt { s16 d; s16 pad; void (*f)(void *, void *); } VEnt;
typedef struct VTbl { u8 pad[0x10]; VEnt e; } VTbl;
typedef struct State { u8 pad[0x14]; VTbl *vt; } State;
typedef struct Owner { u8 pad[0x59]; u8 f59; } Owner;
typedef struct Self {
    Owner *owner;
    u8 pad04[0x98];
    State *states[6];
    u32 cur;    /* 0xB4 */
    u32 next;   /* 0xB8 */
} Self;

void WMLeaderStateAttack_v1(Self *self) {
    u32 n = self->next;
    State *s;
    self->cur = n;
    if (n >= 6) {
        self->owner->f59 = 0;
        return;
    }
    s = self->states[n];
    s->vt->e.f((u8 *) s + s->vt->e.d, self->owner);
}
