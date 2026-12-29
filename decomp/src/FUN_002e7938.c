#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char pad0[0x4F8]; V3 pos; } Obj;
void FUN_002e7dc8(Obj *self);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void FUN_002e7938(Obj *self) {
    V3 pos;

    v3_set(&pos, 3836.0f, -0.383f, 15.0f);
    self->pos = pos;
    FUN_002e7dc8(self);
}
