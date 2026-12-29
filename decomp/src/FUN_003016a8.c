#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Owner { char pad0[0x59]; s8 f59; char pad5A[0x4B6]; s32 f510; } Owner;
typedef struct VEnt { s16 delta; s16 index; s32 (*fn)(void *, Owner *); } VEnt;
typedef struct State { char pad0[8]; VEnt *vt; } State;
typedef struct Obj {
    Owner *owner;
    char pad4[0xDC];
    State *states[5];
    u32 cur;
} Obj;

void TheKeyStateAttack_v3(Obj *self) {
    if (self->cur < 5) {
        State *s = self->states[self->cur];
        VEnt *e = &s->vt[5];
        if (e->fn((char *)s + e->delta, self->owner) == 0) {
            self->owner->f510 = 0;
            self->owner->f59 = 0;
        }
    }
}
