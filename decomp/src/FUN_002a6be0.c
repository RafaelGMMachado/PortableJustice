/* Construtor: conta min(altura / 9 * 0.5, 24) itens e grava o y e o estado de cada um. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    s16 delta;
    s16 index;
    void *func;
} VEntry2A6BE0;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ f32 y;
} Rect2A6BE0;

typedef struct {
    /* 0x00 */ VEntry2A6BE0 *vtbl;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ f32 height;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ f32 width;
} Owner2A6BE0;

typedef struct {
    /* 0x00 */ Owner2A6BE0 *owner;
    /* 0x04 */ void *vtbl;
    /* 0x08 */ f32 rowY[24];
    /* 0x68 */ s32 rowState[24];
    /* 0xC8 */ s32 count;
    /* 0xCC */ f32 width;
} Obj2A6BE0;

typedef Rect2A6BE0 *(*RectFn2A6BE0)(void *);

extern s32 D_003C2090[];

static inline const s32 *min_ref(const s32 *a, const s32 *b) {
    return *b < *a ? b : a;
}

Obj2A6BE0 *ElectricalFieldEffect_construct(Obj2A6BE0 *self, Owner2A6BE0 *owner) {
    s32 max;
    s32 fit;
    f32 y;
    f32 step;
    s32 i;
    VEntry2A6BE0 *e;
    Rect2A6BE0 *rect;

    self->vtbl = D_003C2090;
    self->owner = owner;
    max = 24;
    fit = (s32)(owner->height / 9.0f * 0.5f);
    self->count = *min_ref(&max, &fit);
    e = &owner->vtbl[1];
    rect = ((RectFn2A6BE0)e->func)((u8 *)owner + e->delta);
    y = rect->y + self->owner->height;
    step = (self->owner->height + 10.0f) / (f32)self->count;
    self->width = self->owner->width;
    for (i = 0; i < self->count; i++) {
        self->rowY[i] = y;
        self->rowState[i] = 0;
        y -= step;
    }
    return self;
}
