#include "../include/function_names.h"
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct {
    char pad0[0x10];
    u32 buttons;
    char pad14[0xC];
    f32 x;
    f32 y;
} Pad;

typedef struct {
    char pad0[0x44];
    s32 player;
} Obj;

extern s32 D_003FABF4;
extern s32 D_003FABE8[2];

signed char player_pad_index(s32 i);
Pad *pad_input(s32 i);

static inline f32 pad_amount(s32 i) {
    f32 x = pad_input(i)->x;
    Pad *q = pad_input(i);
    f32 v;
    x = __builtin_fabsf(x);
    asm(""); /* segura o abs.s de x antes da leitura de y, como no original; não gera código */
    v = x + __builtin_fabsf(q->y);
    if (pad_input(i)->buttons & 0x400) {
        v += 0.5f;
    }
    return v;
}

s32 FUN_0010cf60(Obj *self) {
    s32 i;
    s32 best;
    s32 p;
    f32 v;
    f32 bestAmount;

    for (i = 0; i < D_003FABF4; i++) {
        p = player_pad_index(D_003FABE8[i]);
        if (p == self->player) {
            if (__builtin_fabsf(pad_input(p)->x) >= 0.5f) {
                return self->player;
            }
            if (__builtin_fabsf(pad_input(p)->y) >= 0.9f) {
                return self->player;
            }
            if (pad_input(p)->buttons & 0x400) {
                return self->player;
            }
        }
    }
    best = player_pad_index(D_003FABE8[0]);
    bestAmount = 0.0f;
    for (i = 1; i < D_003FABF4; i++) {
        p = player_pad_index(D_003FABE8[i]);
        v = pad_amount(p);
        if (bestAmount < v) {
            best = p;
            bestAmount = v;
        }
    }
    return best;
}
