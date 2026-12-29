#include "../include/common.h"

static inline f32 fmin_s(f32 a, f32 b) {
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

typedef struct {
    /* 0x00 */ char pad0[0x4C];
    /* 0x4C */ s32 active;
    /* 0x50 */ s32 cur;
    /* 0x54 */ s32 prev;
    /* 0x58 */ char pad58[0x28];
    /* 0x80 */ f32 rate;
    /* 0x84 */ char pad84[8];
    /* 0x8C */ f32 step;
    /* 0x90 */ s32 count;
    /* 0x94 */ char pad94[0xC];
    /* 0xA0 */ f32 start;
    /* 0xA4 */ f32 now;
    /* 0xA8 */ f32 end;
    /* 0xAC */ f32 key[2];
    /* 0xB4 */ char padB4[0x14];
    /* 0xC8 */ f32 frac;
    /* 0xCC */ char padCC[0x20];
    /* 0xEC */ f32 value;
} Self;

void FUN_00109ea8(Self *self) {
    if (self->active == 0) {
        s32 prev;

        self->rate = 1.0f;
        prev = self->cur;
        self->step = 0.04f;
        self->active = 1;
        self->cur = 1;
        self->prev = prev;
        self->count = 0;
        self->frac = 1.0f - ((self->now - self->start) / (self->end - self->start));
        self->value = self->key[prev] + (self->key[self->cur] - self->key[prev]) * fmin_s(1.0f, self->rate);
    }
}
