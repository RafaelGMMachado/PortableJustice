#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s32 x, y; } V2i;

typedef struct {
    /* 0x000 */ s32 f0;
    /* 0x004 */ u8 list[0x108];
    /* 0x10C */ V2i range;
    /* 0x114 */ s16 count;
    /* 0x116 */ s16 pad116;
    /* 0x118 */ s32 f118;
} Self;

extern void FUN_00106570(void *);

static inline void v2i_set(V2i *v, s32 x, s32 y) {
    v->x = x;
    v->y = y;
}

void StandardAnimation_v1(Self *self) {
    V2i zero;

    FUN_00106570(self->list);
    v2i_set(&zero, 0, 0);
    self->range = zero;
    self->count = 0;
    self->f118 = 0;
}
