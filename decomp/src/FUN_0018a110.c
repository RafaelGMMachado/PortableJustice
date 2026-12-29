#include "../include/function_names.h"
typedef struct Pad { unsigned short buttons; unsigned char rx; unsigned char ry; unsigned char lx; unsigned char ly; } Pad;
typedef struct Prev { int buttons; int count; } Prev;
typedef struct Input {
    char pad0[0xC];
    int held;
    int pressed;
    int repeat;
    float x0;
    float y0;
    float x1;
    float y1;
} Input;

extern struct { int n; } D_003F7E00;
asm(".extern D_003F7E00, 4");
extern struct { int n; } D_003F7E04;
asm(".extern D_003F7E04, 4");
extern struct { int n; } D_003F7E0C;
asm(".extern D_003F7E0C, 4");
extern int D_003FAF8C;
extern void FUN_0018a700(int, int, float *, float *);

void pad_input_update(Input *self, Pad *pad, Prev *prev)
{
    int old = prev->buttons;

    self->held = pad->buttons;
    if (D_003F7E0C.n != 0) {
        self->held &= 0xF7FF;
        D_003F7E0C.n--;
    }
    FUN_0018a700(pad->lx, pad->ly, &self->x1, &self->y1);
    FUN_0018a700(pad->rx, pad->ry, &self->x0, &self->y0);
    if (self->x0 > 0.8f)
        self->held |= 0x800000;
    if (self->x0 < -0.8f)
        self->held |= 0x400000;
    if (self->y0 > 0.8f)
        self->held |= 0x200000;
    if (self->y0 < -0.8f)
        self->held |= 0x100000;
    self->repeat = self->pressed = (self->held ^ old) & self->held;
    if (self->held != 0 && self->held == prev->buttons) {
        if (++prev->count >= 0x15 && (prev->count & 3) == 0)
            self->repeat = self->held;
    } else {
        prev->count = 0;
    }
    if (D_003FAF8C != 0) {
        self->x0 = self->y0 = 0.0f;
        self->y1 = 0.0f;
        self->x1 = 0.0f;
        self->pressed &= D_003F7E04.n | D_003F7E00.n;
        self->held &= D_003F7E04.n | D_003F7E00.n;
        self->repeat &= D_003F7E04.n | D_003F7E00.n;
    }
    prev->buttons = self->held;
}
